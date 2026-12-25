#ifndef CIDBASE_H
#define CIDBASE_H

#include "cIdObject.h"
#include "cMsgManager.h"
#include "types.h"

/* A mode of the program: the menus, the other screens or a battle (cRoom). Only one runs at a time. */
class cIdBase
{
public:
    cIdBase();
    virtual ~cIdBase();
    virtual int execute() = 0;
    virtual void toRelease() = 0;
    /* These three functions do nothing. */
    virtual void init() = 0;
    virtual void main() = 0;
    virtual void release() = 0;

    void playSE(u32 no, int kind);
    void playEffectID(u32 no, f32 *pos, s8 priority, u32 kind);
    void hideEffectID(u32 no, u32 kind);
    void resumeEffectID(u32 no, u32 kind);
    void deleteEffectID(u32 no, u32 kind);
    void trans();
    void commonInit();
    void commonMove();
    void commonRelease();

    cTexManager texManager; /* 0x000 */
    cMsgManager msgManager; /* 0x020 */
    u32 seBankNo;           /* 0x520: the sound bank of the screen */
    /* 0x524: virtual table */
    /* size 0x530 */
};

/* A file with the images of a screen, as saved by an editor: this header, then one IDPARTS_ENTRY for each group. */
struct IDPARTS_HEADER
{
    u16 num; /* 0x00: number of groups */
    u8 field_0x02[0xE]; /* 0x02: not used */
    /* size 0x10 */
};

struct IDPARTS_ENTRY
{
    u16 polyNum;    /* 0x00 */
    u16 workSize;   /* 0x02: in bytes */
    u8 field_0x04[4]; /* 0x04: not used */
    u32 polyOffset; /* 0x08: offset of its PolyData from the start of the file */
    u32 workOffset; /* 0x0C: offset of the data that belongs to the screen */
    /* size 0x10 */
};

int IDSave_LoadOpen(int fileNo, void **file);
void IDSave_LoadClose(void **file);
/* Copies at most polyNum PolyData to poly and at most workSize bytes to work. */
int IDSave_ReadIDPartsData(void *file, u8 no, void *poly, u8 polyNum, void *work, int workSize);

#endif
