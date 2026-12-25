/* Registers of the devices of the main processor (Sony's eeregs). */
#ifndef EEREGS_H
#define EEREGS_H

#include "types.h"

/* Timer 0 */
#define T0_COUNT ((volatile u32 *)0x10000000)
#define T0_MODE ((volatile u32 *)0x10000010)
#define T0_COMP ((volatile u32 *)0x10000020)

/* The Graphics Synthesizer: display registers */
#define GS_PMODE ((volatile u64 *)0x12000000)
#define GS_SMODE2 ((volatile u64 *)0x12000020)
#define GS_DISPFB1 ((volatile u64 *)0x12000070)
#define GS_DISPLAY1 ((volatile u64 *)0x12000080)
#define GS_DISPFB2 ((volatile u64 *)0x12000090)
#define GS_DISPLAY2 ((volatile u64 *)0x120000A0)
#define GS_BGCOLOR ((volatile u64 *)0x120000E0)
#define GS_CSR ((volatile u64 *)0x12001000)

/* GS_CSR: a vertical blank has happened (writing the bit clears it), and which field is shown */
#define GS_CSR_VSINT 0x8
#define GS_CSR_FIELD_SHIFT 13

/* DMA channel 1, to the vector unit VU1 */
#define D1_CHCR ((volatile u32 *)0x10009000)
#define D1_MADR ((volatile u32 *)0x10009010)
#define D1_QWC ((volatile u32 *)0x10009020)
#define D1_TADR ((volatile u32 *)0x10009030)

/* DMA channel 2, to the graphics interface (GIF) */
#define D2_CHCR ((volatile u32 *)0x1000A000)
#define D2_MADR ((volatile u32 *)0x1000A010)
#define D2_QWC ((volatile u32 *)0x1000A020)
#define D2_TADR ((volatile u32 *)0x1000A030)

/* DMA channel 8, from the scratchpad */
#define D8_CHCR ((volatile u32 *)0x1000D000)

/* Status of the DMA controller: one bit for each channel that has finished */
#define D_STAT ((volatile u32 *)0x1000E010)

/* The scratchpad, the fast memory of the processor, and its address for the DMA controller */
#define SCRATCHPAD 0x70000000
#define SCRATCHPAD_DMA 0x80000000
#define SPR ((QWORD *)SCRATCHPAD)

/* Main memory, accessed without the cache */
#define UNCACHED 0x30000000

/* T0_MODE: what the timer counts and when it raises an interrupt */
typedef struct tT_MODE
{
    u32 CLKS : 2; /* 0x003: TIMER_CLOCK_HBLANK */
    u32 GATE : 1; /* 0x004 */
    u32 GATS : 1; /* 0x008 */
    u32 GATM : 2; /* 0x030 */
    u32 ZRET : 1; /* 0x040: restarts from 0 at T0_COMP */
    u32 CUE : 1;  /* 0x080: the timer runs */
    u32 CMPE : 1; /* 0x100: an interrupt at T0_COMP */
    u32 OVFE : 1; /* 0x200 */
    u32 EQUF : 1; /* 0x400 */
    u32 OVFF : 1; /* 0x800 */
    u32 pad12 : 20;
} tT_MODE;

#define TIMER_CLOCK_HBLANK 3
#define TIMER_GATE_VBLANK 0x08
#define TIMER_COUNT 0x80

/* Values of CHCR: transfer from memory in chain mode, the tags are transferred too. */
enum
{
    DMA_CHAIN_TTE = 0x45,
    DMA_START = 0x100
};

#endif
