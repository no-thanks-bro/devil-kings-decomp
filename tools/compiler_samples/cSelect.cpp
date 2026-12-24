//@ getInt__7cSelect setLoop__7cSelectb getInt__11cSelectListUi setLoop__11cSelectListUib
#include "sample.h"

class cSelect
{
public:
    enum
    {
        KIND_INT = 0
    };
    int getInt();
    void setLoop(bool on);

    s32 kind;  /* 0x00 */
    s32 value; /* 0x04 */
    u8 field_0x08[0x10];
    bool loop; /* 0x18 */
    u8 field_0x1C[4];
};

int cSelect::getInt()
{
    if (kind != KIND_INT)
        return 0;
    return value;
}

void cSelect::setLoop(bool on)
{
    loop = on;
}

class cSelectList
{
public:
    enum
    {
        SELECT_NOW = 0xFFFF,
        SELECT_MAX = 20
    };
    int getInt(u32 no);
    void setLoop(u32 no, bool on);

    cSelect select[SELECT_MAX]; /* 0x000 */
    u8 field_0x280[4];
    u32 now; /* 0x284 */
};

int cSelectList::getInt(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    return select[no].getInt();
}

void cSelectList::setLoop(u32 no, bool on)
{
    if (no == SELECT_NOW)
        no = now;
    select[no].setLoop(on);
}
