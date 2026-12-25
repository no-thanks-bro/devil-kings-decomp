#ifndef MODEL_H
#define MODEL_H

#include "types.h"

class cObj;

/* Creates the joints of a model from its file (mdb, see cMdb.h). num = number of joints, 0 = all joints of the file. */
void createPartsList_Mdb(cObj *obj, u32 mdb, int num);
/* Resets the existing joints to the pose in the file. */
void copyPartsList_Mdb(cObj *obj, u32 mdb);

#endif
