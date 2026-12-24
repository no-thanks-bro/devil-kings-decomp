#ifndef CGALLERY_H
#define CGALLERY_H

#include "cIdBase.h"

/* Movies and music that were seen and heard. */
class cGallery : public cIdBase
{
public:
    cGallery();
    virtual ~cGallery();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0x750];
    /* size 0xC80 */
};

#endif
