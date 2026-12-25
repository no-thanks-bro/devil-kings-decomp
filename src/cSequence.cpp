/* The sequence of a motion: which flags and sounds it has between two frames. */
#include "cSequence.h"
#include "cDebug.h"
#include <new>

/* The sound of an entry; if it has none, the previous one stays. */
inline int NewSe(int se, int before)
{
    if (se != SeqKey::NO_SE)
        return se;
    return before;
}

cSequence::cSequence()
{
    field_0x00 = 0.0f;
    field_0x04 = 0.0f;
    info = NULL;
    key = NULL;
}

cSequence::~cSequence()
{
    init();
}

void cSequence::init()
{
}

void cSequence::set(void *data, bool reverse)
{
    init();
    if (data == NULL) {
        info = NULL;
        key = NULL;
    } else {
        info = (SeqInfo *)data;
        key = info->key;
        isReverse = reverse;
    }
}

void cSequence::setFromPack(void *pack, u32 no, bool reverse)
{
    set(GetSeqDataFromPackage(pack, no), reverse);
}

SeqKey *cSequence::get(u32 no)
{
    if (info == NULL || key == NULL)
        return NULL;
    if (no >= info->num)
        return NULL;
    return &key[no];
}

/* The first entry at or after a frame; played backwards, the last one at or before it. */
SeqKey *cSequence::getFromFrameNo(f32 frame, u32 *no)
{
    if (info == NULL || key == NULL) {
        if (no != NULL)
            *no = 0;
        return NULL;
    }
    if (frame < info->startFrame || info->endFrame < frame) {
        if (no != NULL)
            *no = 0;
        return NULL;
    }

    int i = 0;
    u16 keyFrame = (u16)(frame * 64.0f);
    if (!isReverse) {
        for (; i < info->num; i++) {
            if (key[i].frame >= keyFrame)
                break;
        }
    } else {
        for (i = info->num - 1; i > 0; i--) {
            if (key[i].frame <= keyFrame)
                break;
        }
    }

    /* A slip: num itself is behind the last entry, too. */
    if (i > info->num || i < 0)
        return NULL;
    if (no != NULL)
        *no = i;
    return &key[i];
}

/* The flags of all entries after the frame "from", up to the frame "to"; the search begins at entry "no". If there is
   none, but the entries before and after are info->interval apart: the flags that both have. */
u32 cSequence::getFlag(f32 from, f32 to, u32 no, u32 *nextNo, u16 *se)
{
    int foundSe = SeqKey::NO_SE;
    SeqKey *first = get(no);

    if (first == NULL) {
        if (nextNo != NULL)
            *nextNo = no;
        if (se != NULL)
            *se = foundSe;
        return 0;
    }
    if (info->endFrame < to) {
        if (nextNo != NULL)
            *nextNo = no;
        if (se != NULL)
            *se = foundSe;
        return 0;
    }
    f32 frame = SeqFrameToFloat(first->frame);
    if (to < frame) {
        if (nextNo != NULL)
            *nextNo = no;
        if (se != NULL)
            *se = foundSe;
        return 0;
    }

    u32 flag = 0;
    if (from < frame && frame <= to) {
        flag = first->flag;
        foundSe = NewSe(first->se, foundSe);
    }

    SeqKey *next = NULL;
    int num = 0;
    u16 toFrame = (u16)(to * 64.0f);
    int i = no + 1;
    while (i < info->num) {
        next = get(i);
        if (next->frame > toFrame)
            break;
        flag |= next->flag;
        foundSe = NewSe(next->se, foundSe);
        num++;
        i++;
    }

    if (num == 0) {
        if (next == NULL) {
            if (nextNo != NULL)
                *nextNo = no;
            if (se != NULL)
                *se = foundSe;
            return flag;
        }
        f32 nextFrame = SeqFrameToFloat(next->frame);
        if (from < frame && frame < to) {
            if (nextNo != NULL)
                *nextNo = no;
            if (se != NULL)
                *se = foundSe;
            return flag;
        }
        if (nextFrame - frame == info->interval) {
            if (frame != to && no + 1 < info->num)
                flag = first->flag & get(no + 1)->flag;
            else
                flag = first->flag;
            foundSe = NewSe(first->se, foundSe);
        }
    }
    if (nextNo != NULL)
        *nextNo = i - 1;
    if (se != NULL)
        *se = foundSe;
    return flag;
}

/* As getFlag(), for a motion that is played backwards. */
u32 cSequence::getFlag_Rev(f32 from, f32 to, u32 no, u32 *nextNo, u16 *se)
{
    int foundSe = SeqKey::NO_SE;
    SeqKey *first = get(no);

    if (first == NULL) {
        if (nextNo != NULL)
            *nextNo = no;
        if (se != NULL)
            *se = foundSe;
        return 0;
    }
    if (to < info->startFrame) {
        if (nextNo != NULL)
            *nextNo = no;
        if (se != NULL)
            *se = foundSe;
        return 0;
    }
    f32 frame = SeqFrameToFloat(first->frame);
    if (frame < to) {
        if (nextNo != NULL)
            *nextNo = no;
        if (se != NULL)
            *se = foundSe;
        return 0;
    }

    u32 flag = 0;
    if (to <= frame && frame < from) {
        flag = first->flag;
        foundSe = NewSe(first->se, foundSe);
    }

    SeqKey *next = NULL;
    int num = 0;
    u16 toFrame = (u16)(to * 64.0f);
    int i = no;
    i--;
    while (i >= 0) {
        next = get(i);
        if (next->frame < toFrame)
            break;
        flag |= next->flag;
        foundSe = NewSe(next->se, foundSe);
        num++;
        i--;
    }

    if (num == 0) {
        if (next == NULL) {
            if (nextNo != NULL)
                *nextNo = no;
            if (se != NULL)
                *se = foundSe;
            return flag;
        }
        f32 nextFrame = SeqFrameToFloat(next->frame);
        if (to < frame && frame < from) {
            if (nextNo != NULL)
                *nextNo = no;
            if (se != NULL)
                *se = foundSe;
            return flag;
        }
        if (frame - nextFrame == info->interval) {
            /* A slip: <= in place of >=, so the previous entry counts only for the second one. */
            if (frame != to && (int)(no - 1) <= 0)
                flag = first->flag & get(no - 1)->flag;
            else
                flag = first->flag;
            foundSe = NewSe(first->se, foundSe);
        }
    }
    if (nextNo != NULL)
        *nextNo = i + 1;
    if (se != NULL)
        *se = foundSe;
    return flag;
}

u32 cSequence::getFlag2(f32 from, f32 to, u32 *nextNo, u16 *se)
{
    u32 no = 0;

    getFromFrameNo(from, &no);
    return getFlag(from, to, no, nextNo, se);
}

/* Turns the offsets of a file with several sequences into addresses. */
void pkSeqOffsetToPhysicalAddress(void *pack)
{
    if (pack == NULL)
        return;

    SeqPackage *package = (SeqPackage *)pack;
    s8 *id = (s8 *)pack;
    SeqInfo **seq = package->seq;
    if (id[0] != 'p' || id[1] != 'k' || id[2] != 'S' || id[3] != 'q')
        Debug.debugBreak("Packed Sequence以外のファイルがpkSファイルのオフセット->実アドレス変換関数に渡されました。");
    for (int i = 0; i < package->num; i++) {
        if (seq[i] != NULL)
            seq[i] = (SeqInfo *)((u32)seq[i] + (u32)package);
    }
}

SeqPackage *GetSeqInfoFromPackage(void *pack)
{
    return (SeqPackage *)pack;
}

void *GetSeqDataFromPackage(void *pack, u32 no)
{
    if (pack == NULL)
        return NULL;
    if (no >= GetSeqInfoFromPackage(pack)->num)
        return NULL;
    return ((SeqPackage *)pack)->seq[no];
}
