#ifndef CIDDRAWMANAGER_H
#define CIDDRAWMANAGER_H

#include "cIdPoly4FT.h"
#include "cIdPoly4FTM.h"

/* Lends the pictures of the menus out and draws them. */
class cIdDrawManager
{
public:
    cIdPoly4FT *ReqIdPoly4FT();
    cIdPoly4FTM *ReqIdPoly4FTM();
    void ReturnIdObject(cIdObject *object);
    void Reset();
    void Trans();
};

extern cIdDrawManager *grIdDrawManager;

#endif
