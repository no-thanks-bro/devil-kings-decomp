/* The library for loadable modules (SN Systems). */
#ifndef LIBSN_H
#define LIBSN_H

#include "types.h"

extern "C" {
int snInitDllSystem(void *table);
int snDllLoaded(void *module, void *reserved);
int snDllUnload(void *module);
}

#endif
