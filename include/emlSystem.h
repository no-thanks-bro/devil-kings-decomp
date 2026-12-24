#ifndef EMLSYSTEM_H
#define EMLSYSTEM_H

#include "types.h"

/* The sound as a whole: its mode, volumes and fades. A volume goes from 0 to 127. */

#ifdef __cplusplus
extern "C" {
#endif
int mlSysInitSoundEngine(int mode);
int mlSysSetMono(int mono);
int mlSysSetMasterVolume(int volume);
int mlSysSetBankVolume(int bank, int volume);
int mlSysSetMasterFade(int volume, int time);
int mlSysSetBankFade(int bank, int volume, int time);
int mlSysResetMasterFade();
int mlSysResetBankFade(int bank);
#ifdef __cplusplus
}
#endif

#endif
