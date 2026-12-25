#ifndef STDARG_H
#define STDARG_H

typedef char *va_list;

/* The arguments passed in registers are stored in front of those on the stack. */
#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
/* Each argument takes 8 bytes. */
#define va_arg(ap, type) ((ap) += 8, *(type *)((ap) - 8))
#define va_end(ap) ((void)0)

#endif
