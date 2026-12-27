// defs.h -- what the files of the film player share (from Sony's sample code). Their prototypes and structures are in include/

#ifndef INTRO_DEFS_H
#define INTRO_DEFS_H

#include "common.h"

/*
================
DmaAddr

The address as the DMA controller takes it
================
*/
static inline void *DmaAddr(void *val)
{
    return (void *) ((u_int) val & 0x0FFFFFFF);
}

/*
================
UncAddr

The same memory, past the data cache
================
*/
static inline void *UncAddr(void *val)
{
    return (void *) (((u_int) val & 0x0FFFFFFF) | 0x20000000);
}

#endif
