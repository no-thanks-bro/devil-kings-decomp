#ifndef EECTRL_H
#define EECTRL_H

#include "types.h"

/* Ends an interrupt handler: enables interrupts again. */
inline void ExitHandler()
{
    __asm__ volatile("sync\n"
                     "ei");
}

/* Halts the program for the debugger. */
inline void breakpoint()
{
    __asm__ volatile("break 0");
}

/* Saves the stack pointer in *save and switches to another stack. */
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
