#ifndef CLISTCTRL_H
#define CLISTCTRL_H

/* A list of objects that carry the links themselves (their members for the next and the previous one have no common name or place). */
template <class T>
class cListCtrl
{
public:
    cListCtrl() {}
    virtual ~cListCtrl() {}
    void clear()
    {
        first = 0;
        last = 0;
        num = 0;
    }

    T *first; /* 0x0 */
    T *last;  /* 0x4 */
    int num;  /* 0x8 */
    /* 0xC: virtual table */
};

#endif
