/* Capcom's memory card library: one card, one folder, a save file with several data slots, and the icon files.
   Requests run in the background: mcExecute() does one step per frame, mcGetStatus() returns the state. */
#ifndef MC_H
#define MC_H

#include "types.h"

/* The bits of mcGetStatus() that mean it waits for an input */
enum
{
    MC_WAIT_YES_NO = 1 << 31,     /* mcInputYesNo() */
    MC_WAIT_CHECK = 0x40000000,   /* mcInputCheck() */
    MC_WAIT_PORT = 0x20000000,    /* mcInputPortNo() */
    MC_WAIT_DATA = 0x10000000,    /* mcInputDataNo() */
    MC_ACCESS_ERROR = 0x08000000  /* not an input: mcGetAccessErrorRslt() returns the reason */
};

/* mcGetStatus() */
enum
{
    MC_IDLE = 0,
    MC_START = 1,
    MC_CHECK_CARD = 2,
    MC_LOAD_SYSTEM = 3,
    MC_LOAD_SYSTEM_END = 0x04 | MC_WAIT_CHECK,
    MC_NO_CARD_ASK = 0x05 | MC_WAIT_YES_NO,
    MC_NO_SPACE_ASK = 0x06 | MC_WAIT_YES_NO,
    MC_CARD_OK = 0x07 | MC_WAIT_YES_NO,
    MC_NO_SAVE_FILE_ASK = 0x08 | MC_WAIT_YES_NO,
    MC_NO_CARD = 0x0A | MC_WAIT_CHECK,
    MC_FORMAT_ASK = 0x0B | MC_WAIT_YES_NO,
    MC_FORMAT = 0x0C,
    MC_FORMAT_ERROR = 0x0D | MC_WAIT_CHECK,
    MC_CREATE_ASK = 0x0E | MC_WAIT_YES_NO,
    MC_CREATE = 0x0F,
    MC_CREATE_ERROR = 0x10 | MC_WAIT_CHECK | MC_ACCESS_ERROR,
    MC_WAIT_CREATE_DATA = 0x11, /* a file has no contents yet: mcSetFileWorkArea(), mcSetFileCreateData() */
    MC_LOAD_HEADER = 0x12,
    MC_LOAD_HEADER_ERROR = 0x13 | MC_WAIT_CHECK | MC_ACCESS_ERROR,
    MC_SELECT_DATA = 0x14 | MC_WAIT_DATA,
    MC_OVERWRITE_ASK = 0x16 | MC_WAIT_YES_NO,
    MC_SAVE = 0x17,
    MC_SAVE_ERROR = 0x18 | MC_WAIT_CHECK | MC_ACCESS_ERROR,
    MC_SAVE_END = 0x19 | MC_WAIT_CHECK,
    MC_NO_SPACE = 0x1A | MC_WAIT_CHECK,
    MC_INVALID_FILE = 0x1B | MC_WAIT_CHECK,
    MC_INVALID_DATA = 0x1C | MC_WAIT_CHECK,
    MC_NO_SAVE_FILE = 0x1D | MC_WAIT_CHECK,
    MC_LOAD_END = 0x1F | MC_WAIT_CHECK,
    MC_LOAD = 0x20,
    MC_LOAD_ERROR = 0x21 | MC_WAIT_CHECK | MC_ACCESS_ERROR,
    MC_BROKEN_SYSTEM_ASK = 0x22 | MC_WAIT_YES_NO,
    /* The library never gets here, only the menu asks for them. GUESS: the names, by the texts of the menu */
    MC_SELECT_PORT = 0x09 | MC_WAIT_PORT,
    MC_SAVE_ASK = 0x15 | MC_WAIT_YES_NO,
    MC_LOAD_ASK = 0x1E | MC_WAIT_YES_NO
};

/* Return values of the functions */
enum
{
    MC_OK = 1,
    MC_ERROR_BUSY = -1,
    MC_ERROR_NO_FOLDER = -2,
    MC_ERROR_NO_FILE_INFO = -3,
    MC_ERROR_NO_WORK = -4,
    MC_ERROR_FILE_NO = -5,
    MC_ERROR_ALREADY_SET = -6,
    MC_ERROR_NOT_SET = -7,
    MC_ERROR_FILE_TYPE = -8,
    MC_ERROR_NO_TARGET = -10,
    MC_ERROR_INPUT = -11,
    MC_ERROR_NOT_ASKED = -12
};

/* Special argument of mcInputPortNo() and mcInputDataNo(), instead of a number */
enum { MC_INPUT_CANCEL = -2 };

/* mcGetAccessErrorRslt() */
enum
{
    MC_ACCESS_OK,
    MC_ACCESS_FAILED,
    MC_ACCESS_NO_FORMAT,
    MC_ACCESS_FULL,
    MC_ACCESS_SIZE, /* the data was not read or written completely */
    MC_ACCESS_DENIED
};

/* A file */
enum
{
    MC_FILE_NONE = -1,
    MC_FILE_SAVE = 0
};

enum { MC_CARD_NUM = 1, MC_FILE_NUM = 5 };

/* Follows each part of the save file */
typedef struct MC_TRAILER
{
    u16 state; /* state: TRAILER_... */
    u16 sum;
} MC_TRAILER;

/* A data slot in the save file */
typedef struct MC_DATA
{
    u32 flag;       /* 0x0 */
    u8 *header;     /* 0x4 */
    MC_TRAILER *trailer; /* 0x8: trailer of the header */
} MC_DATA;

typedef struct MC_FILE
{
    u32 flag;        /* 0x00 */
    char name[32];   /* 0x04 */
    int size;        /* 0x24 */
    int type;        /* 0x28: MC_FILE_... */
    int data_num;    /* 0x2C: this and the following members up to body_size are only for the save file */
    int sys_size;    /* 0x30 */
    int header_size; /* 0x34 */
    int body_size;   /* 0x38 */
    u8 *create_data; /* 0x3C: contents of the other files */
} MC_FILE;

/* The save file in memory: everything but the bodies, of which only one is loaded */
typedef struct MC_REQUEST
{
    int file;                 /* 0x00 */
    u8 *buf;                  /* 0x04 */
    u8 *sys;                  /* 0x08 */
    MC_TRAILER *sys_trailer;  /* 0x0C */
    MC_DATA *data;            /* 0x10 */
    u8 *body;                 /* 0x14 */
    MC_TRAILER *body_trailer; /* 0x18 */
} MC_REQUEST;

typedef struct MC_WORK
{
    void (*exec)(void);     /* 0x000: the function of the current request */
    char folder[32];        /* 0x004 */
    u32 card[MC_CARD_NUM];     /* 0x024 */
    MC_FILE file[MC_FILE_NUM]; /* 0x028 */
    MC_REQUEST req;         /* 0x168 */
    int status;             /* 0x184 */
    int step;               /* 0x188: state of the request */
    int error;              /* 0x18C */
    int result;             /* 0x190: result of the operation */
    int op_step;            /* 0x194 */
    int broken;             /* 0x198: 1 = the data was not read or written completely */
    int retry;              /* 0x19C */
    int fd;                 /* 0x1A0 */
    int port;               /* 0x1A4 */
    int file_no;            /* 0x1A8 */
    int data_no;            /* 0x1AC */
    int offset;             /* 0x1B0 */
    int size;               /* 0x1B4 */
    u8 *buf;                /* 0x1B8 */
    int req_file;           /* 0x1BC */
    int watch_port;         /* 0x1C0 */
    int select;             /* 0x1C4 */
    int cmd;                /* 0x1C8 */
    int ret;                /* 0x1CC: return value of the library */
    int type;               /* 0x1D0 */
    int free;               /* 0x1D4 */
    int format;             /* 0x1D8 */
} MC_WORK;

#ifdef __cplusplus
extern "C" {
#endif
extern MC_WORK mcWork;
void mcInitialize(void);
void mcExecute(void);
int mcGetStatus(void);
int mcGetAccessErrorRslt(void);
int mcGetFolderCluster(void);
int mcGetTargetPortNo(void);
int mcGetTargetFileId(void);
u8 *mcGetPtrSysCfg(u32 no);
u8 *mcGetPtrDataHeader(u32 no, int data_no);
u8 *mcGetPtrDataBody(u32 no);
void mcInitSystem(void);
void mcSetCurrentFolder(const char *name);
int mcSetFileInfo(u32 no, char *name, int size, int type);
int mcSetSaveFileInfo(u32 no, const char *name, int data_num, u32 sys_size, u32 header_size, u32 body_size);
int mcSetFileCreateData(u32 no, u8 *data);
int mcGetFileWorkSize(u32 no);
int mcSetFileWorkArea(u32 no, u8 *buf);
int mcFreeFileWorkArea(void);
int mcIsExistCard(int port);
int mcIsExistFreeSpace(int port);
int mcIsExistSaveFile(int port);
int mcIsInvalidSaveData(int port);
int mcIsNewCard(int port);
int mcIsFormat(int port);
int mcIsExistFile(int no);
int mcIsInvalidFile(int no);
int mcIsExistData(int data_no);
int mcIsInvalidData(int data_no);
int mcInputYesNo(u32 no);
int mcInputCheck(void);
int mcInputPortNo(int port);
int mcInputDataNo(int data_no);
int mcRequestFirstCheck(void);
int mcRequestFirstCheckSysLoad(u32 no, u8 *buf);
int mcRequestSave(u32 no, u8 *buf);
int mcRequestLoad(u32 no, u8 *buf);
int checkCardStatus(int port);
int watchCardStatus(int port);
#ifdef __cplusplus
}
#endif

#endif
