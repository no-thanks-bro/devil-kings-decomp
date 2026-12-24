#ifndef CMSGMANAGER_H
#define CMSGMANAGER_H

#include "types.h"
#include "vec.h"

/* The texts of one screen, with their letters. */
class cMsgManager
{
public:
    /* A letter or sign from the texture of the screen itself */
    struct EXTERNAL_CHAR
    {
        VEC field_0x00;
        VEC field_0x10;
    };

    enum
    {
        EXTERNAL_CHAR_MAX = 32
    };

    cMsgManager();
    ~cMsgManager();
    void init(u32 a);
    void initExternalChar();
    void release();
    int setExternalChar(u32 no, f32 *a, f32 *b);

    u8 field_0x000[0x100];
    EXTERNAL_CHAR externalChar[EXTERNAL_CHAR_MAX]; /* 0x100 */
    /* size 0x500 */
};

#endif
