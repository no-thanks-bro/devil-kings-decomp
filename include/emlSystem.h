#ifndef EMLSYSTEM_H
#define EMLSYSTEM_H

#include "types.h"

/* The global sound settings: mode, volumes and fades. Volumes range from 0 to 127. */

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
