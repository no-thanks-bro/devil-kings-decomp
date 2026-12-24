#ifndef MODEL_H
#define MODEL_H

#include "types.h"

class cObj;

/* Makes the joints of a model from its file (mdb, see cMdb.h). num = how many, 0 = as many as the file says. */
void createPartsList_Mdb(cObj *obj, u32 mdb, int num);
/* Puts the joints that are there into the pose of the file. */
void copyPartsList_Mdb(cObj *obj, u32 mdb);

#endif
