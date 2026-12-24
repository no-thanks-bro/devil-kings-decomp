#ifndef CEMWEP_H
#define CEMWEP_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"

class cEmBase;

class cEmWep : public cEnemy
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void move() = 0;
    virtual void ofs_pos_set();
    virtual void Main();
    virtual void Release();
    void atk_req(ATK_CK_WORK &, f32, f32);
    inline cEmWep(); /* inline, not written yet */
    virtual ~cEmWep() {}
    virtual void Dm_ck() {}
    virtual void sp_init() {}
    cEnemy *getOyaPtr() { return oyaPtr; }
    void setOyaPtr(cEmBase *a) { oyaPtr = (cEnemy *)a; }

    u8 field_0x640[0x4];     /* 0x640 */
    s16 field_0x644;         /* 0x644 ? */
    u8 field_0x646[0x2];     /* 0x646 */
    cEmWep *next;            /* 0x648: list of cEmGroupInfo::stockWep */
    cEmWep *prev;            /* 0x64C */
    cEnemy *oyaPtr;          /* 0x650 */
    u8 field_0x654[0xC];     /* 0x654 */
    int field_0x660;         /* 0x660 ? */
    int field_0x664;         /* 0x664 ? */
    f32 field_0x668;         /* 0x668 */
    f32 field_0x66c;         /* 0x66C */
    int field_0x670;         /* 0x670 ? */
    int field_0x674;         /* 0x674 ? */
    f32 field_0x678;         /* 0x678 ? */
    f32 field_0x67c;         /* 0x67C ? */
    int field_0x680;         /* 0x680 */
    int field_0x684;         /* 0x684 ? */
    f32 field_0x688;         /* 0x688 */
    f32 field_0x68c;         /* 0x68C */
    u8 field_0x690[0x4];     /* 0x690 */
    int field_0x694;         /* 0x694 */
    ATK_CK_WORK field_0x698; /* 0x698 */
    /* size 0x6D0 */
};

#endif
