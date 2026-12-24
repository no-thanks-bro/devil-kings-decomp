/* Capcom's memory card library: one card, one folder, a save file with several places for data and the files of its icon.
   A request runs in the background: mcExecute() does a step of it in each frame, mcGetStatus() says where it is. */
#ifndef MC_H
#define MC_H

#include "types.h"

/* The bits of mcGetStatus() with which it waits for an answer */
enum {
    MC_WAIT_YES_NO = 1 << 31,     /* mcInputYesNo() */
    MC_WAIT_CHECK = 0x40000000,   /* mcInputCheck() */
    MC_WAIT_PORT = 0x20000000,    /* mcInputPortNo() */
    MC_WAIT_DATA = 0x10000000,    /* mcInputDataNo() */
    MC_ACCESS_ERROR = 0x08000000  /* mcGetAccessErrorRslt() */
};

/* mcGetStatus() */
enum {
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
    MC_BROKEN_SYSTEM_ASK = 0x22 | MC_WAIT_YES_NO
};

/* What the functions return */
enum {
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

/* What mcInputPortNo() and mcInputDataNo() take besides a number */
enum { MC_INPUT_CANCEL = -2 };

/* mcGetAccessErrorRslt() */
enum {
    MC_ACCESS_OK,
    MC_ACCESS_FAILED,
    MC_ACCESS_NO_FORMAT,
    MC_ACCESS_FULL,
    MC_ACCESS_SIZE, /* not all was read or written */
    MC_ACCESS_DENIED
};

/* A file */
enum {
    MC_FILE_NONE = -1,
    MC_FILE_SAVE = 0
};

#ifdef __cplusplus
extern "C" {
#endif
void mcInitialize(void);
void mcExecute(void);
int mcGetStatus(void);
int mcGetAccessErrorRslt(void);
int mcGetFolderCluster(void);
int mcGetTargetPortNo(void);
int mcGetTargetFileId(void);
u8* mcGetPtrSysCfg(u32 no);
u8* mcGetPtrDataHeader(u32 no, int data_no);
u8* mcGetPtrDataBody(u32 no);
void mcInitSystem(void);
void mcSetCurrentFolder(const char* name);
int mcSetFileInfo(u32 no, char* name, int size, int type);
int mcSetSaveFileInfo(u32 no, const char* name, int data_num, u32 sys_size, u32 header_size, u32 body_size);
int mcSetFileCreateData(u32 no, u8* data);
int mcGetFileWorkSize(u32 no);
int mcSetFileWorkArea(u32 no, u8* buf);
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
int mcRequestFirstCheckSysLoad(u32 no, u8* buf);
int mcRequestSave(u32 no, u8* buf);
int mcRequestLoad(u32 no, u8* buf);
int checkCardStatus(int port);
int watchCardStatus(int port);
#ifdef __cplusplus
}
#endif

#endif
