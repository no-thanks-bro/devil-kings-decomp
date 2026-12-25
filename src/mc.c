/* Capcom's memory card library: checks, formats, saves and loads. One step in each frame. */
#include "mc.h"
#include "libc.h"
#include "libmc.h"
#include "mcapp.h"
#include "sifdev.h"
#include "stdio.h"

/* The state of a card */
#define CARD_EXIST 0x1
#define CARD_FREE_SPACE 0x2
#define CARD_SAVE_FILE 0x4
#define CARD_NEW 0x8
#define CARD_FORMAT 0x10
#define CARD_INVALID_DATA 0x20

/* The state of a file */
#define FILE_EXIST 0x1
#define FILE_TOO_LARGE 0x2
#define FILE_TOO_SMALL 0x4

/* The state of a data slot in the save file */
#define DATA_EXIST 0x1
#define DATA_INVALID 0x2

/* mcWork.select: the answer of the player */
#define SELECT_NONE -1
#define SELECT_CANCEL -2
#define SELECT_YES 0
#define SELECT_NO 1
#define SELECT_CHECK 2

/* mcWork.result */
#define RESULT_BUSY -1
#define RESULT_OK 0
#define RESULT_ERROR 1
#define RESULT_BROKEN 2
#define RESULT_CHANGED 3
#define RESULT_NO_TARGET 4

/* MC_TRAILER.state */
#define TRAILER_EMPTY 0
#define TRAILER_USED 1
#define TRAILER_INVALID 2

/* mcWork.step: the states that the three requests jump to; they start with 0 */
#define STEP_QUIT -1 /* no state has this number: the request ends */
#define STEP_QUIT_2 999 /* the same, after a "no" to MC_OVERWRITE_ASK */
#define STEP_NEXT_CARD 10
#define STEP_LOAD_HEADER 10
#define STEP_SELECT 20
#define STEP_FORMAT 30
#define STEP_LOAD 30
#define STEP_CREATE 40
#define STEP_CREATE_FILE 42
#define STEP_SAVE 50
#define STEP_ASK 100
#define STEP_ERROR 100
#define STEP_END 200 /* the message at the end */
#define STEP_NO_SPACE_ASK 300

/* sceMcSync(): only checks whether the last call has finished: 0 = no, 1 = yes */
#define MC_NO_WAIT 1
/* An error code below this: the card counts as removed */
#define RET_CARD_LOST -10
/* The entries of a folder that are read: the files, "." and ".." */
#define DIR_MAX (MC_FILE_NUM + 2)

/* The size of a part together with its trailer */
#define FULL_SIZE(size) ((size) + (int)sizeof(MC_TRAILER))

int MC_access_type;

static sceMcTblGetDir dirTable[DIR_MAX];
MC_WORK mcWork;

static void clearCard(u32 *card);
static void clearFile(MC_FILE *file);
static void clearRequest(void);
static void startExec(void (*exec)(void));
static void endExec(void);
static int checkFolderName(void);
static int checkFileInfo(int no);
static int checkAllFileInfo(void);
static void clearSelect(void);
static void setSum(u8 *data, int size);
static int checkSum(u8 *data, int size);
static void clearData(void);
static void judgeFirstCheck(void);
static void execFirstCheck(void);
static void execSave(void);
static void execLoad(void);
static void startOp(void);
static void endOp(int result);
static void setError(int ret);
static int opRead(int port, int no, u8 *buf, int offset, int size);
static int opWrite(int port, int no, u8 *buf, int offset, int size);
static int opMakeFolder(int port);
static int opCreateFile(int port, int no);
static int opCreateSaveFile(int port, int no);
static int opFormat(int port);

void mcInitialize(void)
{
    scePrintf("CAPCOM RD3 Memory Card System Ver.%s-%d\n", "1.11", 1);
    sceMcInit();
    memset(&mcWork, 0, sizeof(mcWork));
}

void mcExecute(void)
{
    if (mcWork.exec != NULL) {
        mcWork.exec();
    }
}

int mcGetStatus(void)
{
    if (mcWork.exec != NULL) {
        return mcWork.status;
    }
    return MC_IDLE;
}

int mcGetAccessErrorRslt(void)
{
    if (!(mcGetStatus() & MC_ACCESS_ERROR)) {
        return MC_ACCESS_OK;
    }
    return mcWork.error;
}

/* Returns the number of clusters of 1024 bytes that the folder takes. */
int mcGetFolderCluster(void)
{
    int num;
    MC_FILE *file;

    if (checkAllFileInfo() < 0) {
        return MC_ERROR_NO_FILE_INFO;
    }
    num = 2;
    file = &mcWork.file[0];
    do {
        num += (file->size + 1023) / 1024;
        file++;
    } while (file < &mcWork.file[MC_FILE_NUM]);
    return num + 3;
}

int mcGetTargetPortNo(void)
{
    if ((u32)mcGetStatus() <= MC_START) {
        return MC_ERROR_NO_TARGET;
    }
    return mcWork.port;
}

int mcGetTargetFileId(void)
{
    if ((u32)mcGetStatus() <= MC_START) {
        return MC_ERROR_NO_TARGET;
    }
    return mcWork.file_no;
}

u8 *mcGetPtrSysCfg(u32 no)
{
    MC_REQUEST *req = &mcWork.req;
    MC_FILE *file;

    if (no >= MC_FILE_NUM || (file = &mcWork.file[no])->type != MC_FILE_SAVE || file->sys_size == 0) {
        return NULL;
    }
    if (req->file != no) {
        return NULL;
    }
    return req->sys;
}

u8 *mcGetPtrDataHeader(u32 no, int data_no)
{
    MC_REQUEST *req = &mcWork.req;
    MC_DATA *data;
    MC_FILE *file;

    if (no >= MC_FILE_NUM || (file = &mcWork.file[no])->type != MC_FILE_SAVE || req->file != no || file->data_num <= 0) {
        return NULL;
    }
    if (file->header_size <= 0) {
        return NULL;
    }
    data = &req->data[data_no];
    return data->header;
}

u8 *mcGetPtrDataBody(u32 no)
{
    MC_REQUEST *req = &mcWork.req;
    MC_FILE *file;

    if (no >= MC_FILE_NUM || (file = &mcWork.file[no])->type != MC_FILE_SAVE || req->file != no || file->data_num <= 0) {
        return NULL;
    }
    if (file->body_size <= 0) {
        return NULL;
    }
    return req->body;
}

void mcInitSystem(void)
{
    int i;

    for (i = 0; i < MC_CARD_NUM; i++) {
        clearCard(&mcWork.card[i]);
    }
    for (i = 0; i < MC_FILE_NUM; i++) {
        clearFile(&mcWork.file[i]);
    }
    clearRequest();
}

void mcSetCurrentFolder(const char *name)
{
    strcpy(mcWork.folder, name);
}

int mcSetFileInfo(u32 no, char *name, int size, int type)
{
    MC_FILE *file;

    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    file = &mcWork.file[no];
    if (file->type != MC_FILE_NONE) {
        return MC_ERROR_ALREADY_SET;
    }
    strcpy(file->name, strlwr(name));
    file->size = size;
    file->type = type;
    file->data_num = 0;
    file->sys_size = 0;
    file->header_size = 0;
    file->body_size = 0;
    return MC_OK;
}

int mcSetSaveFileInfo(u32 no, const char *name, int data_num, u32 sys_size, u32 header_size, u32 body_size)
{
    MC_FILE *file;
    int size;

    if (no != 0) {
        return MC_ERROR_FILE_NO;
    }
    file = &mcWork.file[0];
    if (file->type != MC_FILE_NONE) {
        return MC_ERROR_ALREADY_SET;
    }
    strcpy(file->name, name);
    file->type = MC_FILE_SAVE;
    file->data_num = data_num;
    file->sys_size = (sys_size + 3) / 4 * 4;
    file->header_size = (header_size + 3) / 4 * 4;
    file->body_size = (body_size + 3) / 4 * 4;
    size = FULL_SIZE(file->sys_size);
    size += FULL_SIZE(file->header_size) * data_num;
    size += FULL_SIZE(file->body_size) * data_num;
    file->size = size;
    return MC_OK;
}

int mcSetFileCreateData(u32 no, u8 *data)
{
    MC_FILE *file;

    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    file = &mcWork.file[no];
    if (file->type == MC_FILE_NONE) {
        return MC_ERROR_NOT_SET;
    }
    if (file->type == MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    file->create_data = data;
    return MC_OK;
}

int mcGetFileWorkSize(u32 no)
{
    MC_FILE *file;
    int size;

    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    file = &mcWork.file[no];
    if (file->type == MC_FILE_NONE) {
        return MC_ERROR_NO_FILE_INFO;
    }
    if (file->type != MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    size = FULL_SIZE(file->sys_size);
    size += FULL_SIZE(file->header_size) * file->data_num;
    size += FULL_SIZE(file->body_size);
    size += file->data_num * (int)sizeof(MC_DATA);
    return size;
}

/* Divides buf among the parts of the save file. */
int mcSetFileWorkArea(u32 no, u8 *buf)
{
    MC_REQUEST *req = &mcWork.req;
    MC_FILE *file;
    MC_DATA *data;
    int i;

    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    file = &mcWork.file[no];
    if (file->type == MC_FILE_NONE) {
        return MC_ERROR_NO_FILE_INFO;
    }
    if (file->type != MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    req->buf = buf;
    req->data = (MC_DATA *)buf;
    buf += file->data_num * sizeof(MC_DATA);
    req->sys = buf;
    buf += file->sys_size;
    req->sys_trailer = (MC_TRAILER *)buf;
    buf += sizeof(MC_TRAILER);
    data = req->data;
    for (i = 0; i < file->data_num; i++) {
        data->header = buf;
        buf += file->header_size;
        data->trailer = (MC_TRAILER *)buf;
        buf += sizeof(MC_TRAILER);
        data++;
    }
    req->body = buf;
    buf += file->body_size;
    req->body_trailer = (MC_TRAILER *)buf;
    req->file = no;
    return MC_OK;
}

int mcFreeFileWorkArea(void)
{
    if (mcWork.req.file == -1) {
        return MC_ERROR_NO_WORK;
    }
    clearRequest();
    return MC_OK;
}

int mcIsExistCard(int port)
{
    u32 *card = &mcWork.card[port];

    return *card & CARD_EXIST;
}

int mcIsExistFreeSpace(int port)
{
    u32 *card = &mcWork.card[port];

    if (*card & CARD_FREE_SPACE) {
        return 1;
    }
    return 0;
}

int mcIsExistSaveFile(int port)
{
    u32 *card = &mcWork.card[port];

    if (*card & CARD_SAVE_FILE) {
        return 1;
    }
    return 0;
}

int mcIsInvalidSaveData(int port)
{
    u32 *card = &mcWork.card[port];

    if (*card & CARD_INVALID_DATA) {
        return 1;
    }
    return 0;
}

int mcIsNewCard(int port)
{
    u32 *card = &mcWork.card[port];

    if (*card & CARD_NEW) {
        return 1;
    }
    return 0;
}

int mcIsFormat(int port)
{
    u32 *card = &mcWork.card[port];

    if (*card & CARD_FORMAT) {
        return 1;
    }
    return 0;
}

int mcIsExistFile(int no)
{
    MC_FILE *file = &mcWork.file[no];

    return file->flag & FILE_EXIST;
}

int mcIsInvalidFile(int no)
{
    MC_FILE *file = &mcWork.file[no];

    if (file->flag & (FILE_TOO_LARGE | FILE_TOO_SMALL)) {
        return 1;
    }
    return 0;
}

int mcIsExistData(int data_no)
{
    MC_DATA *data = &mcWork.req.data[data_no];

    return data->flag & DATA_EXIST;
}

int mcIsInvalidData(int data_no)
{
    MC_DATA *data = &mcWork.req.data[data_no];

    if (data->flag & DATA_INVALID) {
        return 1;
    }
    return 0;
}

int mcInputYesNo(u32 no)
{
    if (mcWork.select != SELECT_NONE) {
        return MC_ERROR_NOT_ASKED;
    }
    if (no >= 2) {
        return MC_ERROR_INPUT;
    }
    if (!(mcGetStatus() & MC_WAIT_YES_NO)) {
        return MC_ERROR_NOT_ASKED;
    }
    mcWork.select = no;
    return MC_OK;
}

int mcInputCheck(void)
{
    if (mcWork.select != SELECT_NONE) {
        return MC_ERROR_NOT_ASKED;
    }
    if (!(mcGetStatus() & MC_WAIT_CHECK)) {
        return MC_ERROR_NOT_ASKED;
    }
    mcWork.select = SELECT_CHECK;
    return MC_OK;
}

int mcInputPortNo(int port)
{
    if (mcWork.select != SELECT_NONE) {
        return MC_ERROR_NOT_ASKED;
    }
    if (port >= MC_CARD_NUM || (port < 0 && port != MC_INPUT_CANCEL)) {
        return MC_ERROR_INPUT;
    }
    if (!(mcGetStatus() & MC_WAIT_PORT)) {
        return MC_ERROR_NOT_ASKED;
    }
    mcWork.select = port;
    return MC_OK;
}

int mcInputDataNo(int data_no)
{
    if (mcWork.select != SELECT_NONE) {
        return MC_ERROR_NOT_ASKED;
    }
    if (data_no >= mcWork.file[mcWork.file_no].data_num || (data_no < 0 && data_no != MC_INPUT_CANCEL)) {
        return MC_ERROR_INPUT;
    }
    if (!(mcGetStatus() & MC_WAIT_DATA)) {
        return MC_ERROR_NOT_ASKED;
    }
    mcWork.select = data_no;
    return MC_OK;
}

int mcRequestFirstCheck(void)
{
    if (mcGetStatus() != MC_IDLE) {
        return MC_ERROR_BUSY;
    }
    if (checkFolderName() < 0) {
        return MC_ERROR_NO_FOLDER;
    }
    if (checkAllFileInfo() < 0) {
        return MC_ERROR_NO_FILE_INFO;
    }
    startExec(execFirstCheck);
    return MC_OK;
}

int mcRequestFirstCheckSysLoad(u32 no, u8 *buf)
{
    if (mcGetStatus() != MC_IDLE) {
        return MC_ERROR_BUSY;
    }
    if (checkFolderName() < 0) {
        return MC_ERROR_NO_FOLDER;
    }
    if (checkAllFileInfo() < 0) {
        return MC_ERROR_NO_FILE_INFO;
    }
    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    if (mcWork.file[no].type != MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    mcSetFileWorkArea(no, buf);
    mcWork.req_file = no;
    startExec(execFirstCheck);
    return MC_OK;
}

int mcRequestSave(u32 no, u8 *buf)
{
    if (mcGetStatus() != MC_IDLE) {
        return MC_ERROR_BUSY;
    }
    if (checkFolderName() < 0) {
        return MC_ERROR_NO_FOLDER;
    }
    if (checkAllFileInfo() < 0) {
        return MC_ERROR_NO_FILE_INFO;
    }
    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    if (mcWork.file[no].type != MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    mcSetFileWorkArea(no, buf);
    mcWork.req_file = no;
    startExec(execSave);
    return MC_OK;
}

int mcRequestLoad(u32 no, u8 *buf)
{
    if (mcGetStatus() != MC_IDLE) {
        return MC_ERROR_BUSY;
    }
    if (checkFolderName() < 0) {
        return MC_ERROR_NO_FOLDER;
    }
    if (checkAllFileInfo() < 0) {
        return MC_ERROR_NO_FILE_INFO;
    }
    if (no >= MC_FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    if (mcWork.file[no].type != MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    mcSetFileWorkArea(no, buf);
    mcWork.req_file = no;
    startExec(execLoad);
    return MC_OK;
}

static void clearCard(u32 *card)
{
    *card = 0;
}

static void clearFile(MC_FILE *file)
{
    file->flag = 0;
    file->type = MC_FILE_NONE;
    file->create_data = NULL;
}

static void clearRequest(void)
{
    MC_REQUEST *req = &mcWork.req;

    req->file = -1;
    req->sys = NULL;
    req->sys_trailer = NULL;
    req->data = NULL;
    req->body = NULL;
    req->body_trailer = NULL;
}

static void startExec(void (*exec)(void))
{
    mcWork.exec = exec;
    mcWork.step = 0;
    mcWork.status = MC_START;
}

static void endExec(void)
{
    mcWork.exec = NULL;
}

static int checkFolderName(void)
{
    if (mcWork.folder[0] == '\0') {
        return -1;
    }
    return 1;
}

static int checkFileInfo(int no)
{
    MC_FILE *file = &mcWork.file[no];

    if (file->type == MC_FILE_NONE) {
        return -1;
    }
    return 1;
}

static int checkAllFileInfo(void)
{
    int i;

    for (i = 0; i < MC_FILE_NUM; i++) {
        if (checkFileInfo(i) == -1) {
            return -1;
        }
    }
    return 1;
}

static void clearSelect(void)
{
    mcWork.select = SELECT_NONE;
}

/* Stores the checksum of the data and of its trailer in the trailer; the algorithm is that of the internet protocol. */
static void setSum(u8 *data, int size)
{
    MC_TRAILER *trailer = (MC_TRAILER *)(data + size);
    u16 *p = (u16 *)data;
    u32 sum = 0;

    trailer->sum = 0;
    size += sizeof(MC_TRAILER);
    while (size > 1) {
        sum += *p++;
        size -= 2;
    }
    if (size > 0) {
        sum += *p & 0xFF00;
    }
    sum = (sum & 0xFFFF) + (sum >> 16);
    trailer->sum = ~((sum >> 16) + sum);
}

/* Returns 1 if the checksum in the trailer is right. */
static int checkSum(u8 *data, int size)
{
    u16 *p = (u16 *)data;
    u32 sum = 0;

    size += sizeof(MC_TRAILER);
    while (size > 1) {
        sum += *p++;
        size -= 2;
    }
    if (size > 0) {
        sum += *p & 0xFF00;
    }
    sum = (sum & 0xFFFF) + (sum >> 16);
    return (u16)((sum >> 16) + sum) == 0xFFFF;
}

static void clearData(void)
{
    MC_REQUEST *req = &mcWork.req;
    MC_FILE *file = &mcWork.file[mcWork.file_no];
    MC_DATA *data = mcWork.req.data;
    int i;

    for (i = 0; i < file->data_num; i++) {
        data->flag = 0;
        data->trailer->state = TRAILER_EMPTY;
        data++;
    }
    req->sys_trailer->state = TRAILER_EMPTY;
    req->body_trailer->state = TRAILER_EMPTY;
}

/* Chooses the card and the question with which the first check ends. */
static void judgeFirstCheck(void)
{
    int state[2];
    int i;

    state[0] = state[1] = -1;
    for (i = 0; i < MC_CARD_NUM; i++) {
        if (!mcIsExistCard(i)) {
            if (mcIsInvalidSaveData(i)) { /* it was lost while opRead() read the system part */
                state[i] = MC_BROKEN_SYSTEM_ASK;
            } else {
                state[i] = MC_NO_CARD_ASK;
            }
        } else if (!mcIsFormat(i)) {
            state[i] = MC_NO_SAVE_FILE_ASK;
        } else if (mcIsExistSaveFile(i)) {
            state[i] = MC_CARD_OK;
        } else if (!mcIsExistFreeSpace(i)) {
            state[i] = MC_NO_SPACE_ASK;
        } else {
            state[i] = MC_NO_SAVE_FILE_ASK;
        }
    }
    if (state[0] == state[1]) {
        mcWork.port = 2; /* both are in the same state */
        mcWork.status = state[0];
    } else if (state[0] == MC_BROKEN_SYSTEM_ASK) {
        mcWork.port = 0;
        mcWork.status = state[0];
    } else if (state[1] == MC_BROKEN_SYSTEM_ASK) {
        mcWork.port = 1;
        mcWork.status = state[1];
    } else if (state[0] == MC_CARD_OK) {
        mcWork.port = 0;
        mcWork.status = state[0];
    } else if (state[1] == MC_CARD_OK) {
        mcWork.port = 1;
        mcWork.status = state[1];
    } else if (state[0] == MC_NO_SAVE_FILE_ASK) {
        mcWork.port = 0;
        mcWork.status = state[0];
    } else if (state[1] == MC_NO_SAVE_FILE_ASK) {
        mcWork.port = 1;
        mcWork.status = state[1];
    } else if (state[0] == MC_NO_SPACE_ASK) {
        mcWork.port = 0;
        mcWork.status = state[0];
    } else if (state[1] == MC_NO_SPACE_ASK) {
        mcWork.port = 1;
        mcWork.status = state[1];
    } else if (state[0] == MC_NO_CARD_ASK) {
        mcWork.port = 0;
        mcWork.status = state[0];
    } else {
        mcWork.port = 1;
        mcWork.status = MC_NO_CARD_ASK;
    }
}

/* The request of mcRequestFirstCheck() and mcRequestFirstCheckSysLoad(): looks for a card that can be used. With a work
   area it also loads the system part of the save file. If no card is suitable, the player is asked what to do. */
static void execFirstCheck(void)
{
    switch (mcWork.step) {
    case 0: /* the first card */
        mcWork.port = 0;
        mcWork.step++;
        /* fall through */
    case 1: /* checks the card */
        startOp();
        mcWork.status = MC_CHECK_CARD;
        mcWork.step++;
        /* fall through */
    case 2: /* until it is checked; without a work area a suitable card ends the request */
        if (checkCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (!mcIsExistCard(mcWork.port)) {
            mcWork.step = STEP_NEXT_CARD;
            break;
        }
        if (mcWork.req.file == -1) {
            if (mcIsFormat(mcWork.port)) {
                if (mcIsExistSaveFile(mcWork.port)) {
                    if (!mcIsInvalidSaveData(mcWork.port)) {
                        mcWork.step = STEP_QUIT;
                    } else {
                        mcWork.step = STEP_NEXT_CARD;
                    }
                } else if (mcIsExistFreeSpace(mcWork.port)) {
                    mcWork.step = STEP_QUIT;
                } else {
                    mcWork.step = STEP_NEXT_CARD;
                }
            } else {
                mcWork.step = STEP_QUIT;
            }
            break;
        }
        if (mcIsFormat(mcWork.port)) {
            if (mcIsExistSaveFile(mcWork.port)) {
                if (!mcIsInvalidSaveData(mcWork.port)) {
                    mcWork.step++;
                } else {
                    mcWork.step = STEP_NEXT_CARD;
                    break;
                }
            } else {
                mcWork.step = STEP_NEXT_CARD;
                break;
            }
        } else {
            mcWork.step = STEP_NEXT_CARD;
            break;
        }
        /* fall through */
    case 3: /* loads the system part */
        mcWork.file_no = mcWork.req.file;
        mcWork.offset = 0;
        mcWork.size = FULL_SIZE(mcWork.file[mcWork.file_no].sys_size);
        mcWork.buf = mcWork.req.sys;
        mcWork.status = MC_LOAD_SYSTEM;
        startOp();
        mcWork.step++;
        /* fall through */
    case 4: /* until it is loaded */
        if (opRead(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (checkSum(mcWork.buf, mcWork.file[mcWork.file_no].sys_size)) {
                mcWork.status = MC_LOAD_SYSTEM_END;
                clearSelect();
                mcWork.step = STEP_END;
                break;
            } else {
                mcWork.card[mcWork.port] |= CARD_INVALID_DATA;
                mcWork.step = STEP_NEXT_CARD;
            }
        } else {
            mcWork.card[mcWork.port] |= CARD_INVALID_DATA;
            mcWork.step = STEP_NEXT_CARD;
        }
        /* fall through */
    case STEP_NEXT_CARD: /* the next card; after the last one the question for the player */
        mcWork.port++;
        if (mcWork.port < MC_CARD_NUM) {
            mcWork.step = 1;
        } else {
            judgeFirstCheck();
            clearSelect();
            mcWork.step = STEP_ASK;
        }
        break;
    case STEP_ASK: /* watches the cards in turn */
        startOp();
        mcWork.watch_port = 0;
        mcWork.step++;
        /* fall through */
    case STEP_ASK + 1: /* until the answer: yes = end, no or another card = back to 0 */
        if (watchCardStatus(mcWork.watch_port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (mcWork.select == SELECT_YES) {
                endExec();
            } else if (mcWork.select == SELECT_NO) {
                mcWork.step = 0;
                mcWork.status = MC_START;
            } else {
                mcWork.watch_port++;
                if (mcWork.watch_port >= MC_CARD_NUM) {
                    mcWork.watch_port = 0;
                }
                startOp();
            }
        } else {
            mcWork.step = 0;
            mcWork.status = MC_START;
        }
        break;
    case STEP_END: /* until the message is confirmed */
        if (mcWork.select == SELECT_CHECK) {
            endExec();
        }
        break;
    default:
        endExec();
        break;
    }
}

/* The request of mcRequestSave(): checks the card, asks before it creates, overwrites or formats, and writes the system
   part, the body and the header of the data slot. If there is no save file yet, it creates the folder and all files. */
static void execSave(void)
{
    MC_REQUEST *req = &mcWork.req;
    MC_FILE *file;
    MC_DATA *data;
    int i;

    switch (mcWork.step) {
    case 0:
        mcWork.port = -1;
        mcWork.select = 0; /* the player is not asked: always the first card */
        mcWork.step++;
        /* fall through */
    case 1: /* checks the card */
        if (mcWork.select == SELECT_NONE) {
            break;
        }
        if (mcWork.select == SELECT_CANCEL) {
            mcWork.step = STEP_QUIT;
            break;
        }
        mcWork.port = mcWork.select;
        clearData();
        startOp();
        mcWork.status = MC_CHECK_CARD;
        mcWork.step++;
        /* fall through */
    case 2: /* until it is checked */
        if (checkCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (!mcIsExistCard(mcWork.port)) {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        if (!mcIsFormat(mcWork.port)) {
            mcWork.step++;
        } else if (!mcIsExistSaveFile(mcWork.port)) {
            if (mcIsExistFreeSpace(mcWork.port)) {
                mcWork.step++;
            } else {
                mcWork.status = MC_NO_SPACE;
                clearSelect();
                mcWork.step = STEP_ERROR;
                break;
            }
        } else if (mcIsInvalidSaveData(mcWork.port)) {
            mcWork.status = MC_INVALID_FILE;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        } else {
            mcWork.step = STEP_LOAD_HEADER;
            break;
        }
        /* fall through */
    case 3: /* asks whether to create the save file */
        mcWork.status = MC_CREATE_ASK;
        clearSelect();
        startOp();
        menu_cursor[0] = SELECT_NO;
        appWork.cursor = SELECT_NO;
        mcWork.step++;
        /* fall through */
    case 4: /* until the answer; card changed or removed = STEP_ERROR, as after the questions below */
        if (watchCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (mcWork.select == SELECT_YES) {
                clearData();
                mcWork.step = STEP_SELECT;
            } else if (mcWork.select == SELECT_NO) {
                endExec();
            } else {
                startOp();
            }
        } else {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        break;
    case STEP_LOAD_HEADER: /* loads the headers of all data slots */
        mcWork.status = MC_LOAD_HEADER;
        mcWork.file_no = mcWork.req.file;
        file = &mcWork.file[mcWork.file_no];
        mcWork.offset = FULL_SIZE(file->sys_size);
        mcWork.size = FULL_SIZE(file->header_size) * file->data_num;
        mcWork.buf = mcWork.req.data->header;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_LOAD_HEADER + 1: /* until they are loaded, then checks their checksums */
        if (opRead(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            file = &mcWork.file[mcWork.file_no];
            data = mcWork.req.data;
            for (i = 0; i < file->data_num; i++) {
                data->flag = 0;
                if (checkSum(data->header, file->header_size)) {
                    if (data->trailer->state != TRAILER_EMPTY) {
                        data->flag |= DATA_EXIST;
                    }
                } else {
                    data->flag |= DATA_EXIST | DATA_INVALID;
                    data->trailer->state = TRAILER_INVALID;
                }
                data++;
            }
            mcWork.step = STEP_SELECT;
        } else {
            mcWork.status = MC_LOAD_HEADER_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        /* fall through */
    case STEP_SELECT: /* the choice of the data slot */
        mcWork.status = MC_SELECT_DATA;
        mcWork.file_no = mcWork.req.file;
        clearSelect();
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_SELECT + 1: /* until the choice; asks before it overwrites */
        if (watchCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (mcWork.select == SELECT_NONE) {
                startOp();
                break;
            }
            if (mcWork.select == SELECT_CANCEL) {
                endExec();
                break;
            }
            mcWork.select = 0; /* whatever the answer is: always the first data slot */
            mcWork.data_no = mcWork.select;
            if (mcIsExistData(mcWork.data_no)) {
                mcWork.status = MC_OVERWRITE_ASK;
                clearSelect();
                menu_cursor[0] = SELECT_NO;
                appWork.cursor = SELECT_NO;
            } else {
                if (!mcIsFormat(mcWork.port)) {
                    mcWork.step = STEP_FORMAT;
                    break;
                }
                mcWork.status = MC_CREATE;
            }
            startOp();
            mcWork.step++;
        } else {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        /* fall through */
    case STEP_SELECT + 2: /* until the answer, if there was a question */
        if (watchCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (mcWork.select == SELECT_NONE) {
                startOp();
                break;
            }
            if (mcWork.select == SELECT_YES) {
                if (!mcIsFormat(mcWork.port)) {
                    mcWork.step = STEP_FORMAT;
                } else if (!mcIsExistSaveFile(mcWork.port)) {
                    mcWork.step = STEP_CREATE;
                } else {
                    mcWork.step = STEP_SAVE;
                }
            } else {
                mcWork.step = STEP_QUIT_2;
            }
        } else {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        break;
    case STEP_FORMAT: /* asks whether to format the card */
        mcWork.status = MC_FORMAT_ASK;
        menu_cursor[0] = SELECT_NO;
        appWork.cursor = SELECT_NO;
        clearSelect();
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_FORMAT + 1: /* until the answer */
        if (watchCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (mcWork.select == SELECT_NONE) {
                startOp();
                break;
            }
            if (mcWork.select == SELECT_YES) {
                mcWork.step++;
            } else {
                endExec();
                break;
            }
        } else {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        /* fall through */
    case STEP_FORMAT + 2: /* formats the card */
        startOp();
        mcWork.status = MC_FORMAT;
        mcWork.step++;
        /* fall through */
    case STEP_FORMAT + 3: /* until it is formatted, then back to STEP_SELECT */
        if (opFormat(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            mcWork.step = STEP_SELECT;
        } else {
            mcWork.status = MC_FORMAT_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        break;
    case STEP_CREATE: /* creates the folder */
        mcWork.status = MC_CREATE;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_CREATE + 1: /* until it is created */
        if (opMakeFolder(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            mcWork.file_no = 0;
            mcWork.step++;
        } else {
            mcWork.status = MC_CREATE_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        /* fall through */
    case STEP_CREATE_FILE: /* the next file; waits until its contents are set */
        file = &mcWork.file[mcWork.file_no];
        if (file->type != MC_FILE_SAVE) {
            if (file->create_data == NULL) {
                mcWork.status = MC_WAIT_CREATE_DATA;
                break;
            }
        } else {
            if (mcWork.req.file != mcWork.file_no) {
                mcWork.status = MC_WAIT_CREATE_DATA;
                break;
            }
            if (mcWork.req.file == mcWork.req_file) {
                req->sys_trailer->state = TRAILER_USED;
                req->body_trailer->state = TRAILER_USED;
                data = req->data;
                for (i = 0; i < file->data_num; i++) {
                    if (i == mcWork.data_no) {
                        data->trailer->state = TRAILER_USED;
                    } else {
                        data->trailer->state = TRAILER_EMPTY;
                    }
                    data++;
                }
            } else {
                req->sys_trailer->state = TRAILER_EMPTY;
                req->body_trailer->state = TRAILER_EMPTY;
                data = req->data;
                for (i = 0; i < file->data_num; i++) {
                    data->trailer->state = TRAILER_EMPTY;
                    data++;
                }
            }
        }
        mcWork.status = MC_CREATE;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_CREATE_FILE + 1: /* until the file is written; after the last one the request ends */
        file = &mcWork.file[mcWork.file_no];
        if (file->type != MC_FILE_SAVE) {
            opCreateFile(mcWork.port, mcWork.file_no);
        } else {
            opCreateSaveFile(mcWork.port, mcWork.file_no);
        }
        if (mcWork.result == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            file->flag = FILE_EXIST;
            mcWork.file_no++;
            if (mcWork.file_no < MC_FILE_NUM) {
                startOp();
                mcWork.step = STEP_CREATE_FILE;
            } else {
                mcWork.card[mcWork.port] |= CARD_SAVE_FILE;
                mcWork.status = MC_SAVE_END;
                clearSelect();
                mcWork.step = STEP_END;
            }
        } else {
            mcWork.status = MC_CREATE_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        break;
    case STEP_SAVE: /* writes the system part */
        mcWork.file_no = mcWork.req.file;
        file = &mcWork.file[mcWork.file_no];
        mcWork.req.sys_trailer->state = TRAILER_USED;
        setSum(mcWork.req.sys, file->sys_size);
        mcWork.offset = 0;
        mcWork.size = FULL_SIZE(file->sys_size);
        mcWork.buf = mcWork.req.sys;
        mcWork.status = MC_SAVE;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_SAVE + 1: /* until it is written, then writes the body */
        if (opWrite(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            file = &mcWork.file[mcWork.file_no];
            mcWork.req.body_trailer->state = TRAILER_USED;
            setSum(mcWork.req.body, file->body_size);
            mcWork.offset = FULL_SIZE(file->sys_size) + FULL_SIZE(file->header_size) * file->data_num
                            + FULL_SIZE(file->body_size) * mcWork.data_no;
            mcWork.size = FULL_SIZE(file->body_size);
            mcWork.buf = mcWork.req.body;
            startOp();
            mcWork.step++;
        } else {
            mcWork.status = MC_SAVE_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.select = SELECT_CHECK;
            break;
        }
        /* fall through */
    case STEP_SAVE + 2: /* until it is written, then writes the header */
        if (opWrite(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result != RESULT_OK) {
            mcWork.status = MC_SAVE_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.select = SELECT_CHECK;
            break;
        }
        file = &mcWork.file[mcWork.file_no];
        data = &mcWork.req.data[mcWork.data_no];
        data->trailer->state = TRAILER_USED;
        setSum(data->header, file->header_size);
        mcWork.offset = FULL_SIZE(file->sys_size) + FULL_SIZE(file->header_size) * mcWork.data_no;
        mcWork.size = FULL_SIZE(file->header_size);
        mcWork.buf = data->header;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_SAVE + 3: /* until it is written */
        if (opWrite(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            mcWork.status = MC_SAVE_END;
            clearSelect();
            mcWork.step = STEP_END;
        } else {
            mcWork.status = MC_SAVE_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.select = SELECT_CHECK;
            break;
        }
        break;
    case STEP_ERROR:
    case STEP_END: /* until the message is confirmed */
        if (mcWork.select == SELECT_CHECK) {
            endExec();
        }
        break;
    default:
        endExec();
        break;
    }
}

/* The request of mcRequestLoad(): checks the card, loads the headers of all data slots and then the body of the chosen
   one. With MC_ACCESS_AUTO_LOAD the player does not choose. */
static void execLoad(void)
{
    MC_FILE *file;
    MC_DATA *data;
    int i;

    switch (mcWork.step) {
    case 0:
        mcWork.port = -1;
        mcWork.select = 0; /* the player is not asked: always the first card */
        mcWork.step++;
        /* fall through */
    case 1: /* checks the card */
        if (mcWork.select == SELECT_NONE) {
            break;
        }
        if (mcWork.select == SELECT_CANCEL) {
            mcWork.step = STEP_QUIT;
            break;
        }
        mcWork.port = mcWork.select;
        clearData();
        startOp();
        mcWork.status = MC_CHECK_CARD;
        mcWork.step++;
        /* fall through */
    case 2: /* until it is checked */
        if (checkCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (!mcIsExistCard(mcWork.port)) {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.op_step = 0;
        } else if (!mcIsFormat(mcWork.port)) {
            mcWork.status = MC_NO_SAVE_FILE;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.op_step = 0;
        } else if (!mcIsExistSaveFile(mcWork.port)) {
            if (MC_access_type == MC_ACCESS_AUTO_LOAD) {
                if (!mcIsExistFreeSpace(mcWork.port)) {
                    mcWork.status = MC_NO_SPACE_ASK;
                    clearSelect();
                    startOp();
                    mcWork.op_step = 0;
                    mcWork.step = STEP_NO_SPACE_ASK;
                    menu_cursor[0] = SELECT_NO;
                    appWork.cursor = SELECT_NO;
                } else {
                    mcWork.status = MC_NO_SAVE_FILE;
                    clearSelect();
                    mcWork.step = STEP_ERROR;
                    mcWork.op_step = 0;
                }
            } else {
                mcWork.status = MC_NO_SAVE_FILE;
                clearSelect();
                mcWork.step = STEP_ERROR;
                mcWork.op_step = 0;
            }
        } else if (mcIsInvalidSaveData(mcWork.port)) {
            mcWork.status = MC_INVALID_FILE;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.op_step = 0;
        } else {
            mcWork.step = STEP_LOAD_HEADER;
        }
        break;
    case STEP_LOAD_HEADER: /* loads the headers of all data slots */
        mcWork.status = MC_LOAD_HEADER;
        mcWork.file_no = mcWork.req.file;
        file = &mcWork.file[mcWork.file_no];
        mcWork.offset = FULL_SIZE(file->sys_size);
        mcWork.size = FULL_SIZE(file->header_size) * file->data_num;
        mcWork.buf = mcWork.req.data->header;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_LOAD_HEADER + 1: /* until they are loaded, then checks their checksums */
        if (opRead(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            file = &mcWork.file[mcWork.file_no];
            data = mcWork.req.data;
            for (i = 0; i < file->data_num; i++) {
                data->flag = 0;
                if (checkSum(data->header, file->header_size)) {
                    if (data->trailer->state != TRAILER_EMPTY) {
                        data->flag |= DATA_EXIST;
                    }
                } else {
                    data->flag |= DATA_EXIST | DATA_INVALID;
                    data->trailer->state = TRAILER_INVALID;
                }
                data++;
            }
            if (MC_access_type == MC_ACCESS_AUTO_LOAD) {
                mcWork.step = STEP_LOAD;
            } else {
                mcWork.step = STEP_SELECT;
            }
        } else {
            mcWork.status = MC_LOAD_HEADER_ERROR;
            clearSelect();
            mcWork.step = STEP_ERROR;
            mcWork.op_step = 0;
            mcWork.select = SELECT_CHECK;
        }
        break;
    case STEP_SELECT: /* the choice of the data slot */
        mcWork.file_no = mcWork.req.file;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_SELECT + 1: /* until the player chooses one with valid data */
        if (watchCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            if (mcWork.select == SELECT_NONE) {
                startOp();
                break;
            }
            if (mcWork.select == SELECT_CANCEL) {
                endExec();
                break;
            }
            if (mcIsExistData(mcWork.select) && !mcIsInvalidData(mcWork.select)) {
                mcWork.data_no = mcWork.select;
                clearSelect();
                startOp();
                mcWork.step++;
            } else {
                clearSelect();
                startOp();
                break;
            }
        } else {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        /* fall through */
    case STEP_SELECT + 2: /* checks once more that the card is still there */
        if (watchCardStatus(mcWork.port) == RESULT_BUSY) {
            break;
        }
        mcWork.select = 0;
        if (mcWork.result == RESULT_OK) {
            mcWork.step = STEP_LOAD;
        } else {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        /* fall through */
    case STEP_LOAD: /* loads the body */
        mcWork.file_no = mcWork.req.file;
        file = &mcWork.file[mcWork.file_no];
        mcWork.offset = FULL_SIZE(file->sys_size) + FULL_SIZE(file->header_size) * file->data_num
                        + FULL_SIZE(file->body_size) * mcWork.data_no;
        mcWork.size = FULL_SIZE(file->body_size);
        mcWork.buf = mcWork.req.body;
        mcWork.status = MC_LOAD;
        startOp();
        mcWork.step++;
        /* fall through */
    case STEP_LOAD + 1: /* until it is loaded, then checks its checksum */
        if (opRead(mcWork.port, mcWork.file_no, mcWork.buf, mcWork.offset, mcWork.size) == RESULT_BUSY) {
            break;
        }
        if (mcWork.result == RESULT_OK) {
            file = &mcWork.file[mcWork.file_no];
            data = &mcWork.req.data[mcWork.data_no];
            if (checkSum(mcWork.buf, file->body_size)) {
                mcWork.step = STEP_END;
                mcWork.status = MC_LOAD_END;
            } else {
                data->flag |= DATA_INVALID;
                mcWork.status = MC_INVALID_DATA;
                mcWork.op_step = 0;
                mcWork.step = STEP_ERROR;
            }
        } else {
            mcWork.status = MC_LOAD_ERROR;
            mcWork.step = STEP_ERROR;
            mcWork.op_step = 0;
            mcWork.select = SELECT_CHECK;
        }
        clearSelect();
        break;
    case STEP_ERROR: /* until the message is confirmed or the card is removed */
        if (watchCardStatus(mcWork.port) != RESULT_BUSY && mcWork.result != RESULT_OK) {
            mcWork.status = MC_NO_CARD;
            endExec();
            break;
        }
        if (mcWork.select == SELECT_CHECK) {
            endExec();
        }
        break;
    case STEP_END: /* until the message is confirmed */
        if (mcWork.select == SELECT_CHECK) {
            endExec();
        }
        break;
    case STEP_NO_SPACE_ASK: /* until the answer: yes = end, no = back to 0 */
        if (watchCardStatus(mcWork.port) != RESULT_BUSY && mcWork.result != RESULT_OK) {
            mcWork.status = MC_NO_CARD;
            clearSelect();
            mcWork.step = STEP_ERROR;
            break;
        }
        if (mcWork.select == SELECT_YES) {
            endExec();
        } else if (mcWork.select == SELECT_NO) {
            mcWork.step = 0;
        }
        break;
    default:
        endExec();
        break;
    }
}

static void startOp(void)
{
    mcWork.result = RESULT_BUSY;
    mcWork.op_step = 0;
}

static void endOp(int result)
{
    mcWork.result = result;
    mcWork.op_step = -1;
}

static void setError(int ret)
{
    if (ret >= 0) {
        mcWork.error = MC_ACCESS_OK;
        return;
    }
    switch (ret) {
    case sceMcResNoFormat:
        mcWork.error = MC_ACCESS_NO_FORMAT;
        break;
    case sceMcResFullDevice:
        mcWork.error = MC_ACCESS_FULL;
        break;
    case sceMcResNoEntry:
    case sceMcResDeniedPermit:
    case sceMcResUpLimitHandle:
    case sceMcResFailReplace:
        mcWork.error = MC_ACCESS_DENIED;
        break;
    default:
        mcWork.error = MC_ACCESS_FAILED;
        break;
    }
}

/* Checks the card and all files of the folder; the results are in mcWork.card and MC_FILE::flag. */
int checkCardStatus(int port)
{
    char path[32];
    u32 *card = &mcWork.card[port];
    MC_FILE *file;
    int i;

    switch (mcWork.op_step) {
    case 0: /* until the last call has finished, then clears the old results */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.retry = 0;
        *card = 0;
        file = &mcWork.file[0];
        do {
            file->flag = 0;
            file++;
        } while (file < &mcWork.file[MC_FILE_NUM]);
        mcWork.op_step++;
        /* fall through */
    case 1: /* asks for the type, the free space and the format */
        if (sceMcGetInfo(port, 0, &mcWork.type, &mcWork.free, &mcWork.format) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* until the answer; up to 10 tries */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) != 1) {
            break;
        }
        if (mcWork.ret >= sceMcResNoFormat && mcWork.ret <= sceMcResSucceed) {
            if (mcWork.type == sceMcTypePS2) {
                *card |= CARD_EXIST;
                if (mcWork.format != 0) {
                    *card |= CARD_FORMAT;
                    if (mcWork.free >= mcGetFolderCluster()) {
                        *card |= CARD_FREE_SPACE;
                    }
                    if (mcWork.ret == sceMcResChangedCard) {
                        *card |= CARD_NEW;
                    }
                    mcWork.op_step++;
                } else {
                    if (mcWork.ret == sceMcResNoFormat) {
                        *card |= CARD_NEW;
                    }
                    endOp(RESULT_OK);
                    break;
                }
            } else {
                endOp(RESULT_OK);
                break;
            }
        } else {
            mcWork.retry++;
            if (mcWork.retry < 10) {
                mcWork.op_step--;
            } else {
                endOp(RESULT_OK);
            }
            break;
        }
        /* fall through */
    case 3: /* reads the folder */
        sceSnprintf(path, sizeof(path), "/%s/*", mcWork.folder);
        if (sceMcGetDir(port, 0, path, 0, DIR_MAX, dirTable) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 4: /* until it is read, then compares the names and sizes of the files */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) != 1) {
            break;
        }
        if (mcWork.ret >= 0) {
            *card |= CARD_SAVE_FILE;
            file = &mcWork.file[0];
            do {
                for (i = 0; i < mcWork.ret; i++) {
                    if (strcmp(file->name, (char *)dirTable[i].EntryName) == 0) {
                        file->flag |= FILE_EXIST;
                        if (dirTable[i].FileSizeByte > file->size) {
                            file->flag |= FILE_TOO_LARGE;
                        } else if (dirTable[i].FileSizeByte < file->size) {
                            file->flag |= FILE_TOO_SMALL;
                        }
                        if (file->flag & (FILE_TOO_LARGE | FILE_TOO_SMALL)) {
                            *card |= CARD_INVALID_DATA;
                        }
                        break;
                    }
                }
                if (!(file->flag & FILE_EXIST)) {
                    *card |= CARD_INVALID_DATA;
                }
                file++;
            } while (file < &mcWork.file[MC_FILE_NUM]);
        } else if (mcWork.ret == sceMcResNoFormat || mcWork.ret < RET_CARD_LOST) {
            mcWork.op_step = 0;
            break;
        }
        endOp(RESULT_OK);
        break;
    }
    return mcWork.result;
}

/* Checks whether the card was changed or removed: RESULT_OK = no. */
int watchCardStatus(int port)
{
    switch (mcWork.op_step) {
    case 0: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 1: /* asks for the state of the card */
        if (sceMcGetInfo(port, 0, &mcWork.type, &mcWork.free, &mcWork.format) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* until the answer */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) != 1) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            mcWork.result = RESULT_OK;
        } else if (mcWork.ret == sceMcResChangedCard || mcWork.ret == sceMcResNoFormat) {
            if (mcWork.type == sceMcTypePS2) {
                mcWork.result = RESULT_CHANGED;
            } else {
                mcWork.result = RESULT_OK;
            }
        } else if (mcIsExistCard(port)) {
            mcWork.result = RESULT_NO_TARGET;
        } else {
            mcWork.result = RESULT_OK;
        }
        mcWork.op_step = 0;
        break;
    }
    return mcWork.result;
}

/* The operations: each call does what is possible without waiting. RESULT_BUSY = call it again.
   This one reads a part of a file. */
static int opRead(int port, int no, u8 *buf, int offset, int size)
{
    char path[64];
    MC_FILE *file = &mcWork.file[no];

    switch (mcWork.op_step) {
    case 0: /* checks whether the file can be read */
        if (!mcIsExistCard(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_FAILED;
            break;
        }
        if (!mcIsExistSaveFile(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_DENIED;
            break;
        }
        if (!mcIsExistFile(no)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_DENIED;
            break;
        }
        if (mcIsInvalidFile(no)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_SIZE;
            break;
        }
        mcWork.broken = 0;
        mcWork.op_step++;
        /* fall through */
    case 1: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* opens the file */
        sceSnprintf(path, sizeof(path), "/%s/%s", mcWork.folder, file->name);
        if (sceMcOpen(port, 0, path, SCE_RDONLY) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 3: /* until it is open */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret >= 0) {
            mcWork.fd = mcWork.ret;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            if (mcWork.ret < RET_CARD_LOST) {
                mcWork.card[port] = 0;
            }
            break;
        }
        /* fall through */
    case 4: /* moves to the offset */
        if (sceMcSeek(mcWork.fd, offset, SCE_SEEK_SET) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 5: /* until it is there */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == offset) {
            mcWork.op_step++;
        } else if (mcWork.ret >= 0) {
            mcWork.broken = 1;
            mcWork.op_step = 8; /* only closes the file */
            break;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            if (mcWork.ret < RET_CARD_LOST) {
                mcWork.card[port] = 0;
            }
            break;
        }
        /* fall through */
    case 6: /* reads */
        if (sceMcRead(mcWork.fd, buf, size) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 7: /* until everything is read */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == size) {
            mcWork.op_step++;
        } else if (mcWork.ret >= 0) {
            mcWork.broken = 1;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            if (mcWork.ret < RET_CARD_LOST) {
                mcWork.card[port] = 0;
            }
            break;
        }
        /* fall through */
    case 8: /* closes the file */
        if (sceMcClose(mcWork.fd) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 9: /* until it is closed */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            if (mcWork.broken == 0) {
                endOp(RESULT_OK);
                mcWork.error = MC_ACCESS_OK;
            } else {
                endOp(RESULT_BROKEN);
                mcWork.error = MC_ACCESS_SIZE;
            }
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            if (mcWork.ret < RET_CARD_LOST) {
                mcWork.card[port] = 0;
            }
        }
        break;
    }
    return mcWork.result;
}

/* Writes a part of a file that exists. */
static int opWrite(int port, int no, u8 *buf, int offset, int size)
{
    char path[64];
    MC_FILE *file = &mcWork.file[no];

    switch (mcWork.op_step) {
    case 0: /* checks whether the file can be written */
        if (!mcIsExistCard(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_FAILED;
            break;
        }
        if (!mcIsExistSaveFile(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_DENIED;
            break;
        }
        if (!mcIsExistFile(no)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_DENIED;
            break;
        }
        if (mcIsInvalidFile(no)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_SIZE;
            break;
        }
        mcWork.broken = 0;
        mcWork.op_step++;
        /* fall through */
    case 1: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* opens the file */
        sceSnprintf(path, sizeof(path), "/%s/%s", mcWork.folder, file->name);
        if (sceMcOpen(port, 0, path, SCE_WRONLY) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 3: /* until it is open */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret >= 0) {
            mcWork.fd = mcWork.ret;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 4: /* moves to the offset */
        if (sceMcSeek(mcWork.fd, offset, SCE_SEEK_SET) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 5: /* until it is there */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == offset) {
            mcWork.op_step++;
        } else if (mcWork.ret >= 0) {
            mcWork.broken = 1;
            mcWork.op_step = 8; /* only closes the file */
            break;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 6: /* writes */
        if (sceMcWrite(mcWork.fd, buf, size) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 7: /* until everything is written */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == size) {
            mcWork.op_step++;
        } else if (mcWork.ret >= 0) {
            mcWork.broken = 1;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 8: /* closes the file */
        if (sceMcClose(mcWork.fd) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 9: /* until it is closed */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            if (mcWork.broken == 0) {
                endOp(RESULT_OK);
                mcWork.error = MC_ACCESS_OK;
            } else {
                endOp(RESULT_BROKEN);
                mcWork.error = MC_ACCESS_SIZE;
            }
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
        }
        break;
    }
    return mcWork.result;
}

static int opMakeFolder(int port)
{
    char path[32];

    switch (mcWork.op_step) {
    case 0: /* checks the card */
        if (!mcIsExistCard(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_FAILED;
            break;
        }
        if (!mcIsFormat(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_NO_FORMAT;
            break;
        }
        mcWork.broken = 0;
        mcWork.op_step++;
        /* fall through */
    case 1: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* creates the folder */
        sceSnprintf(path, sizeof(path), "/%s", mcWork.folder);
        if (sceMcMkdir(port, 0, path) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 3: /* until it is created */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            endOp(RESULT_OK);
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
        }
        break;
    }
    return mcWork.result;
}

/* Creates a file and writes its create_data. */
static int opCreateFile(int port, int no)
{
    char path[64];
    MC_FILE *file = &mcWork.file[no];

    switch (mcWork.op_step) {
    case 0: /* checks the card */
        if (!mcIsExistCard(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_FAILED;
            break;
        }
        if (!mcIsFormat(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_NO_FORMAT;
            break;
        }
        mcWork.broken = 0;
        mcWork.op_step++;
        /* fall through */
    case 1: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* creates the file */
        sceSnprintf(path, sizeof(path), "/%s/%s", mcWork.folder, file->name);
        if (sceMcOpen(port, 0, path, SCE_WRONLY | SCE_CREAT) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 3: /* until it is open */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret >= 0) {
            mcWork.fd = mcWork.ret;
            mcWork.buf = file->create_data;
            mcWork.size = file->size;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 4: /* writes the contents */
        if (sceMcWrite(mcWork.fd, mcWork.buf, mcWork.size) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 5: /* until they are written */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == mcWork.size) {
            file->flag |= FILE_EXIST;
            mcWork.op_step++;
        } else if (mcWork.ret >= 0) {
            if (mcWork.size < mcWork.ret) {
                file->flag |= FILE_EXIST | FILE_TOO_LARGE;
            } else {
                file->flag |= FILE_EXIST | FILE_TOO_SMALL;
            }
            mcWork.broken = 1;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 6: /* closes the file */
        if (sceMcClose(mcWork.fd) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 7: /* until it is closed */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            if (mcWork.broken == 0) {
                endOp(RESULT_OK);
                mcWork.error = MC_ACCESS_OK;
            } else {
                endOp(RESULT_BROKEN);
                mcWork.error = MC_ACCESS_SIZE;
            }
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
        }
        break;
    }
    return mcWork.result;
}

/* Creates the save file; every data slot gets the same body. */
static int opCreateSaveFile(int port, int no)
{
    char path[64];
    MC_FILE *file = &mcWork.file[no];
    MC_REQUEST *req = &mcWork.req;
    MC_DATA *data;
    int i;

    switch (mcWork.op_step) {
    case 0: /* checks the card */
        if (!mcIsExistCard(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_FAILED;
            break;
        }
        if (!mcIsFormat(port)) {
            endOp(RESULT_NO_TARGET);
            mcWork.error = MC_ACCESS_NO_FORMAT;
            break;
        }
        mcWork.broken = 0;
        mcWork.op_step++;
        /* fall through */
    case 1: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* creates the file */
        sceSnprintf(path, sizeof(path), "/%s/%s", mcWork.folder, file->name);
        if (sceMcOpen(port, 0, path, SCE_WRONLY | SCE_CREAT) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 3: /* until it is open */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret >= 0) {
            mcWork.fd = mcWork.ret;
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 4: /* calculates the checksums; the first piece to write is the system part with all headers */
        mcWork.data_no = -1;
        mcWork.size = 0;
        setSum(req->sys, file->sys_size);
        mcWork.size += FULL_SIZE(file->sys_size);
        data = req->data;
        for (i = 0; i < file->data_num; i++) {
            setSum(data->header, file->header_size);
            data++;
        }
        mcWork.size += FULL_SIZE(file->header_size) * file->data_num;
        setSum(req->body, file->body_size);
        mcWork.buf = req->sys;
        mcWork.offset = 0;
        mcWork.op_step++;
        /* fall through */
    case 5: /* moves to the position of the piece */
        if (sceMcSeek(mcWork.fd, mcWork.offset, SCE_SEEK_SET) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 6: /* until it is there */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret >= 0) {
            mcWork.op_step++;
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 7: /* writes the piece */
        if (sceMcWrite(mcWork.fd, mcWork.buf, mcWork.size) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 8: /* until it is written */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == mcWork.size) {
            mcWork.op_step++;
        } else if (mcWork.ret >= 0) {
            mcWork.broken = 1;
            mcWork.op_step = 10; /* closes the file; a slip: the break is missing, so case 9 still runs */
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
            break;
        }
        /* fall through */
    case 9: /* the next piece: the body for each data slot */
        mcWork.data_no++;
        if (mcWork.data_no < file->data_num) {
            mcWork.buf = req->body;
            mcWork.offset += mcWork.size;
            mcWork.size = FULL_SIZE(file->body_size);
            mcWork.op_step = 5; /* writes the next body */
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 10: /* closes the file */
        if (sceMcClose(mcWork.fd) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 11: /* until it is closed */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            if (mcWork.broken == 0) {
                endOp(RESULT_OK);
                mcWork.error = MC_ACCESS_OK;
            } else {
                endOp(RESULT_BROKEN);
                mcWork.error = MC_ACCESS_SIZE;
            }
        } else {
            endOp(RESULT_ERROR);
            setError(mcWork.ret);
        }
        break;
    }
    return mcWork.result;
}

static int opFormat(int port)
{
    u32 *card = &mcWork.card[port];

    switch (mcWork.op_step) {
    case 0: /* checks the card */
        if (!mcIsExistCard(port) || mcIsFormat(port)) {
            endOp(RESULT_NO_TARGET);
            break;
        }
        mcWork.broken = 0;
        mcWork.op_step++;
        /* fall through */
    case 1: /* until the last call has finished */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 2: /* formats the card */
        if (sceMcFormat(port, 0) != 0) {
            break;
        }
        mcWork.op_step++;
        /* fall through */
    case 3: /* until it is formatted */
        if (sceMcSync(MC_NO_WAIT, &mcWork.cmd, &mcWork.ret) == 0) {
            break;
        }
        if (mcWork.ret == sceMcResSucceed) {
            *card |= CARD_FORMAT;
            endOp(RESULT_OK);
        } else {
            endOp(RESULT_ERROR);
        }
        break;
    }
    return mcWork.result;
}
