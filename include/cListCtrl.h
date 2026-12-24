#ifndef CLISTCTRL_H
#define CLISTCTRL_H

/* A list of objects that carry the links themselves (their members next and prev). */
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
    T *getFirst() { return first; }
    T *getLast()
    {
        if (!first)
            return 0;
        return last;
    }
    void add(T *obj)
    {
        if (!first) {
            first = obj;
            last = obj;
            obj->prev = 0;
            obj->next = 0;
        } else {
            last->next = obj;
            obj->prev = last;
            obj->next = 0;
            last = obj;
        }
        num++;
    }
    /* Puts obj in front of pos. */
    void insert(T *pos, T *obj)
    {
        if (!pos->prev) {
            obj->prev = 0;
            obj->next = pos;
            pos->prev = obj;
            first = obj;
        } else {
            pos->prev->next = obj;
            obj->next = pos;
            obj->prev = pos->prev;
            pos->prev = obj;
        }
        num++;
    }
    void del(T *obj)
    {
        if (first) {
            if (obj == first) {
                first = obj->next;
                if (first) {
                    first->prev = 0;
                    if (!first->next)
                        last = first;
                } else {
                    last = 0;
                }
            } else {
                T *before = obj->prev;

                before->next = obj->next;
                if (!before->next)
                    last = before;
                else
                    obj->next->prev = before;
            }
            obj->next = 0;
            obj->prev = 0;
            num--;
        }
    }

    T *first; /* 0x0 */
    T *last;  /* 0x4 */
    int num;  /* 0x8 */
    /* 0xC: virtual table */
};

#endif
