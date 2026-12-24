#ifndef EECTRL_H
#define EECTRL_H

#include "types.h"

/* The end of an interrupt handler: interrupts are allowed again. */
inline void ExitHandler()
{
    __asm__ volatile("sync\n"
                     "ei");
}

/* Stops the program, for the debugger. */
inline void breakpoint()
{
    __asm__ volatile("break 0");
}

/* Keeps the address of the stack in *save and takes another one. */
inline void changeStack(void **save, void *stack)
{
    __asm__ volatile("move $8, %0\n"
                     "sw $29, 0($8)\n"
                     "move $29, %1" : : "r"(save), "r"(stack) : "$8");
}

inline void restoreStack(void *stack)
{
    __asm__ volatile("move $29, %0" : : "r"(stack));
}

#endif
