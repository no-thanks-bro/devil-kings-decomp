#ifndef CIDSTRMANAGER_H
#define CIDSTRMANAGER_H

#include "types.h"

/* The names and texts that are pictures. */
class cIdStrManager
{
public:
    void Initialize(int mode);
    void ReleaseTextureALL();
    void Trans(u32 *packet, u32 *end);
    void SetOT();
};

extern cIdStrManager *grIdStrManager;

#endif
