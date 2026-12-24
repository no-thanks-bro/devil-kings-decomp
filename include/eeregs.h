/* Registers of the main processor's devices (Sony's eeregs). */
#ifndef EEREGS_H
#define EEREGS_H

/* Timer 0 */
#define T0_COUNT ((volatile u32*)0x10000000)

/* DMA channel 1, to the vector unit */
#define D1_CHCR ((volatile u32*)0x10009000)
#define D1_MADR ((volatile u32*)0x10009010)
#define D1_QWC ((volatile u32*)0x10009020)
#define D1_TADR ((volatile u32*)0x10009030)

/* DMA channel 2, to the graphics interface */
#define D2_CHCR ((volatile u32*)0x1000A000)
#define D2_MADR ((volatile u32*)0x1000A010)
#define D2_QWC ((volatile u32*)0x1000A020)
#define D2_TADR ((volatile u32*)0x1000A030)

/* DMA channel 8, from the scratchpad */
#define D8_CHCR ((volatile u32*)0x1000D000)

/* What the DMA controller reports: one bit for each channel that is ready */
#define D_STAT ((volatile u32*)0x1000E010)

/* The fast memory of the processor, also as the DMA controller names it */
#define SCRATCHPAD 0x70000000
#define SCRATCHPAD_DMA 0x80000000

/* Values of CHCR: out of the memory, following the tags, which are sent along. */
enum {
    DMA_CHAIN_TTE = 0x45,
    DMA_START = 0x100
};

#endif
