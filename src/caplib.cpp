#include "caplib.h"
#include "cCamera.h"
#include "libc.h"

namespace {
/* Written by the compiler for a namespace without a name. */
void ___symbol_dummy()
{
}
}

extern f32 ecossinTbl[4];

/* For the functions below, which have made the angle a into PI / 2 - |a| and put it into the x of $vf6; the integer register 7 is 1 when a is below 0.
   Leaves the sine of a in the x of $vf4 and its cosine in the y, and 0 in $vf5. */
extern "C" void capVu0ecossin()
{
    __asm__ volatile("lqc2 $vf5, 0(%0)\n"
                     "vmr32.w $vf6, $vf6\n"
                     "vaddx.x $vf4, $vf0, $vf6x\n"
                     "vmul.x $vf6, $vf6, $vf6\n"
                     "vmulx.yzw $vf4, $vf4, $vf0x\n"
                     "vmulw.xyzw $vf8, $vf5, $vf6w\n"
                     "vsub.xyzw $vf5, $vf0, $vf0\n"
                     "vmulx.xyzw $vf8, $vf8, $vf6x\n"
                     "vmulx.xyz $vf8, $vf8, $vf6x\n"
                     "vaddw.x $vf4, $vf4, $vf8w\n"
                     "vmulx.xy $vf8, $vf8, $vf6x\n"
                     "vaddz.x $vf4, $vf4, $vf8z\n"
                     "vmulx.x $vf8, $vf8, $vf6x\n"
                     "vaddy.x $vf4, $vf4, $vf8y\n"
                     "vaddx.x $vf4, $vf4, $vf8x\n"
                     "vaddx.xy $vf4, $vf5, $vf4x\n"
                     "vmul.x $vf7, $vf4, $vf4\n"
                     "vsubx.w $vf7, $vf0, $vf7x\n"
                     "vsqrt Q, $vf7w\n"
                     "vwaitq\n"
                     "vaddq.x $vf7, $vf0, Q\n"
                     "bnez $7, 1f\n"
                     "vaddx.x $vf4, $vf5, $vf7x\n"
                     "b 2f\n"
                     "1:\n"
                     "vsubx.x $vf4, $vf5, $vf7x\n"
                     "2:" : : "r"(ecossinTbl));
}

f32 thetaTbl[4] __attribute__((aligned(16))) = { 1.0f / PI, PI, 0.0f, 0.0f };

f32 Adjust_theta(f32 angle)
{
    f32 out;

    __asm__ volatile("la $9, %2\n"
                     "mfc1 $8, %1\n"
                     "lqc2 $vf6, 0($9)\n"
                     "qmtc2 $8, $vf4\n"
                     "addiu $9, $0, 1\n"
                     "slt $8, $0, $8\n"
                     "qmtc2 $8, $vf5\n"
                     "vmulx.x $vf7, $vf4, $vf6x\n"
                     "vftoi0.x $vf7, $vf7\n"
                     "vmtir $vi2, $vf5x\n"
                     "vmtir $vi1, $vf7x\n"
                     "viaddi $vi3, $vi0, -2\n"
                     "viadd $vi1, $vi1, $vi2\n"
                     "viand $vi1, $vi1, $vi3\n"
                     "vmfir.x $vf7, $vi1\n"
                     "vitof0.x $vf7, $vf7\n"
                     "vmuly.x $vf7, $vf7, $vf6y\n"
                     "vsub.x $vf7, $vf4, $vf7\n"
                     "qmfc2 $8, $vf7\n"
                     "mtc1 $8, %0" : "=f"(out) : "f"(angle), "i"(thetaTbl) : "$8", "$9");
    return out;
}

f32 capVu0Sqrt(f32 value)
{
    f32 root;

    __asm__ volatile("mfc1 $8, %1\n"
                     "qmtc2 $8, $vf4\n"
                     "vsqrt Q, $vf4x\n"
                     "vwaitq\n"
                     "vaddq.x $vf4, $vf0, Q\n"
                     "qmfc2 $2, $vf4\n"
                     "mtc1 $2, %0" : "=f"(root) : "f"(value) : "$2", "$8");
    return root;
}

f32 capVu0Length(f32 *v)
{
    f32 length;

    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "vmul.xyz $vf4, $vf4, $vf4\n"
                     "vaddy.x $vf4, $vf4, $vf4y\n"
                     "vaddz.x $vf4, $vf4, $vf4z\n"
                     "vsqrt Q, $vf4x\n"
                     "vwaitq\n"
                     "vaddq.x $vf4, $vf0, Q\n"
                     "qmfc2 $2, $vf4\n"
                     "mtc1 $2, %0" : "=f"(length) : "r"(v) : "$2");
    return length;
}

f32 capVu0LengthAB(f32 *a, f32 *b)
{
    f32 length;

    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf5, 0(%2)\n"
                     "vsub.xyz $vf4, $vf4, $vf5\n"
                     "vmul.xyz $vf4, $vf4, $vf4\n"
                     "vaddy.x $vf4, $vf4, $vf4y\n"
                     "vaddz.x $vf4, $vf4, $vf4z\n"
                     "vsqrt Q, $vf4x\n"
                     "vwaitq\n"
                     "vaddq.x $vf4, $vf0, Q\n"
                     "qmfc2 $2, $vf4\n"
                     "mtc1 $2, %0" : "=f"(length) : "r"(a), "r"(b) : "$2");
    return length;
}

void capVu0UnitVector(f32 *v)
{
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(v));
}

void capVu0AddVectorXYZ(f32 *out, f32 *a, f32 *b)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf5, 0(%2)\n"
                     "vadd.xyz $vf4, $vf4, $vf5\n"
                     "sqc2 $vf4, 0(%0)" : : "r"(out), "r"(a), "r"(b));
}

void capVu0SubVectorXYZ(f32 *out, f32 *a, f32 *b)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf5, 0(%2)\n"
                     "vsub.xyz $vf4, $vf4, $vf5\n"
                     "sqc2 $vf4, 0(%0)" : : "r"(out), "r"(a), "r"(b));
}

void capVu0NormalizeW(f32 *out, f32 *v)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "vmul.xyz $vf5, $vf4, $vf4\n"
                     "vaddy.x $vf5, $vf5, $vf5y\n"
                     "vaddz.x $vf5, $vf5, $vf5z\n"
                     "vrsqrt Q, $vf0w, $vf5x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf4, $vf4, Q\n"
                     "sqc2 $vf4, 0(%0)" : : "r"(out), "r"(v));
}

void capVu0ScaleVector(f32 *out, f32 *v, f32 scale)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "mfc1 $8, %2\n"
                     "qmtc2 $8, $vf5\n"
                     "vmove.xyzw $vf6, $vf0\n"
                     "vmulx.xyz $vf6, $vf4, $vf5x\n"
                     "sqc2 $vf6, 0(%0)" : : "r"(out), "r"(v), "f"(scale) : "$8");
}

void capVu0ScaleVectorXYZ2(f32 *out, f32 *v, f32 scale)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf6, 0(%0)\n"
                     "mfc1 $8, %2\n"
                     "qmtc2 $8, $vf5\n"
                     "vmulx.xyz $vf6, $vf4, $vf5x\n"
                     "sqc2 $vf6, 0(%0)" : : "r"(out), "r"(v), "f"(scale) : "$8");
}

/* The sine as a sum: the factors of angle^9, ^7, ^5 and ^3 */
f32 sinTbl[4] __attribute__((aligned(16))) = { 2.601887e-06f, -0.00019807414f, 0.0083330255f, -0.16666657f };

f32 capVu0Sin(f32 angle)
{
    __asm__ volatile("mtc1 $0, $f0\n"
                     "c.lt.s %0, $f0\n"
                     "li.s $f0, 1.57079637\n"
                     "bc1f 1f\n"
                     "add.s %0, $f0, %0\n"
                     "addiu $7, $0, 1\n"
                     "j capVu0Sin_calc\n"
                     "1:\n"
                     "sub.s %0, $f0, %0\n"
                     "daddu $7, $0, $0\n"
                     "capVu0Sin_calc:\n"
                     "mfc1 $8, %0\n"
                     "qmtc2 $8, $vf6\n"
                     "la $8, %1\n"
                     "lqc2 $vf5, 0($8)\n"
                     "vmr32.w $vf6, $vf6\n"
                     "vaddx.x $vf4, $vf0, $vf6x\n"
                     "vmul.x $vf6, $vf6, $vf6\n"
                     "vmulx.yzw $vf4, $vf4, $vf0x\n"
                     "vmulw.xyzw $vf8, $vf5, $vf6w\n"
                     "vsub.xyzw $vf5, $vf0, $vf0\n"
                     "vmulx.xyzw $vf8, $vf8, $vf6x\n"
                     "vmulx.xyz $vf8, $vf8, $vf6x\n"
                     "vaddw.x $vf4, $vf4, $vf8w\n"
                     "vmulx.xy $vf8, $vf8, $vf6x\n"
                     "vaddz.x $vf4, $vf4, $vf8z\n"
                     "vmulx.x $vf8, $vf8, $vf6x\n"
                     "vaddy.x $vf4, $vf4, $vf8y\n"
                     "vaddx.x $vf4, $vf4, $vf8x\n"
                     "vaddx.xy $vf4, $vf5, $vf4x\n"
                     "vmul.x $vf7, $vf4, $vf4\n"
                     "vsubx.w $vf7, $vf0, $vf7x\n"
                     "vsqrt Q, $vf7w\n"
                     "vwaitq\n"
                     "vaddq.x $vf7, $vf0, Q\n"
                     "bnez $7, 3f\n"
                     "vaddx.x $vf4, $vf5, $vf7x\n"
                     "b 4f\n"
                     "3:\n"
                     "vsubx.x $vf4, $vf5, $vf7x\n"
                     "4:\n"
                     "qmfc2 $9, $vf4\n"
                     "mtc1 $9, %0" : "=f"(angle) : "i"(sinTbl), "0"(angle) : "$7", "$8", "$9", "$f0");
    return angle;
}

f32 capVu0Cos(f32 angle)
{
    __asm__ volatile("mtc1 $0, $f0\n"
                     "c.lt.s %0, $f0\n"
                     "li.s $f0, 1.57079637\n"
                     "bc1f 1f\n"
                     "add.s %0, $f0, %0\n"
                     "addiu $7, $0, 1\n"
                     "j capVu0Cos_calc\n"
                     "1:\n"
                     "sub.s %0, $f0, %0\n"
                     "daddu $7, $0, $0\n"
                     "capVu0Cos_calc:\n"
                     "mfc1 $8, %0\n"
                     "qmtc2 $8, $vf6\n"
                     "la $8, %1\n"
                     "lqc2 $vf5, 0($8)\n"
                     "vmr32.w $vf6, $vf6\n"
                     "vaddx.x $vf4, $vf0, $vf6x\n"
                     "vmul.x $vf6, $vf6, $vf6\n"
                     "vmulx.yzw $vf4, $vf4, $vf0x\n"
                     "vmulw.xyzw $vf8, $vf5, $vf6w\n"
                     "vsub.xyzw $vf5, $vf0, $vf0\n"
                     "vmulx.xyzw $vf8, $vf8, $vf6x\n"
                     "vmulx.xyz $vf8, $vf8, $vf6x\n"
                     "vaddw.x $vf4, $vf4, $vf8w\n"
                     "vmulx.xy $vf8, $vf8, $vf6x\n"
                     "vaddz.x $vf4, $vf4, $vf8z\n"
                     "vmulx.x $vf8, $vf8, $vf6x\n"
                     "vaddy.x $vf4, $vf4, $vf8y\n"
                     "vaddx.x $vf4, $vf4, $vf8x\n"
                     "vaddx.xy $vf4, $vf5, $vf4x\n"
                     "vmul.x $vf7, $vf4, $vf4\n"
                     "vsubx.w $vf7, $vf0, $vf7x\n"
                     "vsqrt Q, $vf7w\n"
                     "vwaitq\n"
                     "vaddq.x $vf7, $vf0, Q\n"
                     "bnez $7, 3f\n"
                     "vaddx.x $vf4, $vf5, $vf7x\n"
                     "b 4f\n"
                     "3:\n"
                     "vsubx.x $vf4, $vf5, $vf7x\n"
                     "4:\n"
                     "vaddy.x $vf4, $vf5, $vf4y\n"
                     "qmfc2 $9, $vf4\n"
                     "mtc1 $9, %0" : "=f"(angle) : "i"(sinTbl), "0"(angle) : "$7", "$8", "$9", "$f0");
    return angle;
}

void capVu0SinCos(f32 *out, f32 angle)
{
    __asm__ volatile("mtc1 $0, $f0\n"
                     "c.lt.s %1, $f0\n"
                     "li.s $f0, 1.57079637\n"
                     "bc1f 1f\n"
                     "add.s %1, $f0, %1\n"
                     "addiu $7, $0, 1\n"
                     "j capVu0SinCos_calc\n"
                     "1:\n"
                     "sub.s %1, $f0, %1\n"
                     "daddu $7, $0, $0\n"
                     "capVu0SinCos_calc:\n"
                     "mfc1 $8, %1\n"
                     "qmtc2 $8, $vf6\n"
                     "la $8, %2\n"
                     "lqc2 $vf5, 0($8)\n"
                     "vmr32.w $vf6, $vf6\n"
                     "vaddx.x $vf4, $vf0, $vf6x\n"
                     "vmul.x $vf6, $vf6, $vf6\n"
                     "vmulx.yzw $vf4, $vf4, $vf0x\n"
                     "vmulw.xyzw $vf8, $vf5, $vf6w\n"
                     "vsub.xyzw $vf5, $vf0, $vf0\n"
                     "vmulx.xyzw $vf8, $vf8, $vf6x\n"
                     "vmulx.xyz $vf8, $vf8, $vf6x\n"
                     "vaddw.x $vf4, $vf4, $vf8w\n"
                     "vmulx.xy $vf8, $vf8, $vf6x\n"
                     "vaddz.x $vf4, $vf4, $vf8z\n"
                     "vmulx.x $vf8, $vf8, $vf6x\n"
                     "vaddy.x $vf4, $vf4, $vf8y\n"
                     "vaddx.x $vf4, $vf4, $vf8x\n"
                     "vaddx.xy $vf4, $vf5, $vf4x\n"
                     "vmul.x $vf7, $vf4, $vf4\n"
                     "vsubx.w $vf7, $vf0, $vf7x\n"
                     "vsqrt Q, $vf7w\n"
                     "vwaitq\n"
                     "vaddq.x $vf7, $vf0, Q\n"
                     "bnez $7, 3f\n"
                     "vaddx.x $vf4, $vf5, $vf7x\n"
                     "b 4f\n"
                     "3:\n"
                     "vsubx.x $vf4, $vf5, $vf7x\n"
                     "4:\n"
                     "sqc2 $vf4, 0(%0)" : : "r"(out), "f"(angle), "i"(sinTbl) : "$6", "$7", "$8", "$9", "$f0");
}

/* The arc tangent as a sum: the factors of the odd powers from 1 to 15, then PI / 4 */
f32 atanTbl[10] __attribute__((aligned(16))) = {
    0.99999934f, -0.33329856f, 0.19946536f, -0.13908534f, 0.09642004f,
    -0.055909887f, 0.02186123f, -0.004054058f, 0.7853982f, 0.0f
};
/* What is added to it in each eighth of the circle */
f32 quadTbl[8] = { 0.0f, 1.5707964f, 1.5707964f, 3.1415927f, -3.1415927f, -1.5707964f, -1.5707964f, 0.0f };

/* A slip: the first instruction, which should make a 0 to compare with, clears y itself, so y always counts as 0. */
f32 capVu0Atan2(f32 y, f32 x)
{
    f32 angle;

    __asm__ volatile("mtc1 $0, %0\n"
                     "abs.s $f1, %3\n"
                     "abs.s $f2, %0\n"
                     "c.lt.s %0, %0\n"
                     "daddu $9, $0, $0\n"
                     "bc1f 1f\n"
                     "addiu $9, $9, 4\n"
                     "1:\n"
                     "c.eq.s %0, %0\n"
                     "bc1f 2f\n"
                     "c.eq.s %3, %0\n"
                     "bc1t 8f\n"
                     "c.lt.s %3, %0\n"
                     "bc1f 2f\n"
                     "addiu $9, $0, 3\n"
                     "2:\n"
                     "mul.s %3, %3, %0\n"
                     "c.lt.s %3, %0\n"
                     "bc1f 3f\n"
                     "addiu $9, $9, 2\n"
                     "c.lt.s $f2, $f1\n"
                     "bc1f 4f\n"
                     "addiu $9, $9, 1\n"
                     "b 4f\n"
                     "3:\n"
                     "c.lt.s $f1, $f2\n"
                     "bc1f 4f\n"
                     "addiu $9, $9, 1\n"
                     "4:\n"
                     "c.lt.s $f1, $f2\n"
                     "bc1f 5f\n"
                     "mov.s %3, $f2\n"
                     "mov.s %0, $f1\n"
                     "b 6f\n"
                     "5:\n"
                     "mov.s %3, $f1\n"
                     "mov.s %0, $f2\n"
                     "6:\n"
                     "mfc1 $6, %3\n"
                     "mfc1 $7, %0\n"
                     "la $8, %1\n"
                     "lqc2 $vf4, 0($8)\n"
                     "lqc2 $vf5, 16($8)\n"
                     "lqc2 $vf6, 32($8)\n"
                     "qmtc2 $6, $vf1\n"
                     "qmtc2 $7, $vf2\n"
                     "vadd.x $vf3, $vf1, $vf2\n"
                     "vsub.x $vf2, $vf2, $vf1\n"
                     "vdiv Q, $vf2x, $vf3x\n"
                     "vwaitq\n"
                     "vaddq.x $vf1, $vf0, Q\n"
                     "vmul.x $vf2, $vf1, $vf1\n"
                     "vmulax.x ACC, $vf1, $vf4x\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmadday.x ACC, $vf1, $vf4y\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmaddaz.x ACC, $vf1, $vf4z\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmaddaw.x ACC, $vf1, $vf4w\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmaddax.x ACC, $vf1, $vf5x\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmadday.x ACC, $vf1, $vf5y\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmaddaz.x ACC, $vf1, $vf5z\n"
                     "vmul.x $vf1, $vf1, $vf2\n"
                     "vmaddaw.x ACC, $vf1, $vf5w\n"
                     "vmaddw.x $vf1, $vf6, $vf0w\n"
                     "qmfc2 $6, $vf1\n"
                     "mtc1 $6, %0\n"
                     "andi $8, $9, 1\n"
                     "sll $9, $9, 2\n"
                     "la $7, %2\n"
                     "add $9, $9, $7\n"
                     "lw $7, 0($9)\n"
                     "mtc1 $7, %3\n"
                     "beqz $8, 7f\n"
                     "sub.s %0, %3, %0\n"
                     "b 8f\n"
                     "7:\n"
                     "add.s %0, %3, %0\n"
                     "8:" : "=f"(angle) : "i"(atanTbl), "i"(quadTbl), "f"(x), "f"(y) : "$6", "$7", "$8", "$9", "$f0", "$f1", "$f2");
    return angle;
}

f32 capVu0Acos(f32 c)
{
    return atan2f(capVu0Sqrt(1.0f - c * c), c);
}

void capVu0ITOF12Vector(f32 *out, int *v)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "vitof12.xyzw $vf5, $vf4\n"
                     "sqc2 $vf5, 0(%0)" : : "r"(out), "r"(v));
}

/* The types are the wrong way round: v has the floats, out gets the integers. */
void capVu0FTOI12Vector(f32 *out, int *v)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "vftoi12.xyzw $vf5, $vf4\n"
                     "sqc2 $vf5, 0(%0)" : : "r"(out), "r"(v));
}

void capVu0ApplyMatrixXYZ(f32 *out, f32 (*m)[4], f32 *v)
{
    __asm__ volatile("lqc2 $vf4, 0(%2)\n"
                     "lqc2 $vf5, 0(%1)\n"
                     "lqc2 $vf6, 16(%1)\n"
                     "lqc2 $vf7, 32(%1)\n"
                     "vmulax.xyzw ACC, $vf5, $vf4x\n"
                     "vmadday.xyzw ACC, $vf6, $vf4y\n"
                     "vmaddz.xyzw $vf8, $vf7, $vf4z\n"
                     "sqc2 $vf8, 0(%0)" : : "r"(out), "r"(m), "r"(v));
}

void capVu0MulMatrix2(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4])
{
    __asm__ volatile("lqc2 $vf8, 0(%2)\n"
                     "lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf5, 16(%1)\n"
                     "lqc2 $vf6, 32(%1)\n"
                     "lqc2 $vf7, 48(%1)\n"
                     "lqc2 $vf9, 16(%2)\n"
                     "lqc2 $vf10, 32(%2)\n"
                     "lqc2 $vf11, 48(%2)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vmulax.xyzw ACC, $vf4, $vf9x\n"
                     "vmadday.xyzw ACC, $vf5, $vf9y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                     "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
                     "vmulax.xyzw ACC, $vf4, $vf10x\n"
                     "vmadday.xyzw ACC, $vf5, $vf10y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                     "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
                     "vmulax.xyzw ACC, $vf4, $vf11x\n"
                     "vmadday.xyzw ACC, $vf5, $vf11y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                     "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
                     "sqc2 $vf12, 0(%0)\n"
                     "sqc2 $vf13, 16(%0)\n"
                     "sqc2 $vf14, 32(%0)\n"
                     "sqc2 $vf15, 48(%0)" : : "r"(out), "r"(a), "r"(b));
}

void capVu0MulMatrix(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4])
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf5, 16(%1)\n"
                     "lqc2 $vf6, 32(%1)\n"
                     "lqc2 $vf7, 48(%1)\n"
                     "lqc2 $vf8, 0(%2)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "lqc2 $vf9, 16(%2)\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "lqc2 $vf10, 32(%2)\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "lqc2 $vf11, 48(%2)\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "sqc2 $vf12, 0(%0)\n"
                     "vmulax.xyzw ACC, $vf4, $vf9x\n"
                     "vmadday.xyzw ACC, $vf5, $vf9y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n" /* a slip: it should be $vf9w */
                     "sqc2 $vf12, 16(%0)\n"
                     "vmulax.xyzw ACC, $vf4, $vf10x\n"
                     "vmadday.xyzw ACC, $vf5, $vf10y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf10w\n"
                     "sqc2 $vf12, 32(%0)\n"
                     "vmulax.xyzw ACC, $vf4, $vf11x\n"
                     "vmadday.xyzw ACC, $vf5, $vf11y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf11w\n"
                     "sqc2 $vf12, 48(%0)" : : "r"(out), "r"(a), "r"(b));
}

void capCopyMatrix(f32 (*out)[4], f32 (*m)[4])
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "lqc2 $vf5, 16(%1)\n"
                     "lqc2 $vf6, 32(%1)\n"
                     "lqc2 $vf7, 48(%1)\n"
                     "sqc2 $vf4, 0(%0)\n"
                     "sqc2 $vf5, 16(%0)\n"
                     "sqc2 $vf6, 32(%0)\n"
                     "sqc2 $vf7, 48(%0)" : : "r"(out), "r"(m));
}

void Seed_set(f32 seed)
{
    __asm__ volatile("mfc1 $8, %0\n"
                     "qmtc2 $8, $vf5\n"
                     "vrinit R, $vf5x" : : "f"(seed) : "$8");
}

f32 Rand_set1_1()
{
    f32 value;

    __asm__ volatile("vrnext.x $vf5, R\n"
                     "vaddw.x $vf6, $vf0, $vf0w\n"
                     "vaddw.x $vf6, $vf6, $vf0w\n"
                     "vaddw.x $vf7, $vf6, $vf0w\n"
                     "vmul.x $vf5, $vf5, $vf6\n"
                     "vsub.x $vf5, $vf5, $vf7\n"
                     "qmfc2 $2, $vf5\n"
                     "mtc1 $2, %0" : "=f"(value) : : "$2");
    return value;
}

f32 Rand_set0_1()
{
    f32 value;

    __asm__ volatile("vrnext.x $vf5, R\n"
                     "vaddw.x $vf6, $vf0, $vf0w\n"
                     "vsub.x $vf5, $vf5, $vf6\n"
                     "qmfc2 $2, $vf5\n"
                     "mtc1 $2, %0" : "=f"(value) : : "$2");
    return value;
}

f32 Rand_set_sp1_1()
{
    f32 value;

    __asm__ volatile("vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vaddw.x $vf6, $vf0, $vf0w\n"
                     "vaddw.x $vf6, $vf6, $vf0w\n"
                     "vaddw.x $vf7, $vf6, $vf0w\n"
                     "vmul.x $vf5, $vf5, $vf6\n"
                     "vsub.x $vf5, $vf5, $vf7\n"
                     "qmfc2 $2, $vf5\n"
                     "mtc1 $2, %0" : "=f"(value) : : "$2");
    return value;
}

f32 Rand_set_sp0_1()
{
    f32 value;

    __asm__ volatile("vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vrnext.x $vf5, R\n"
                     "vaddw.x $vf6, $vf0, $vf0w\n"
                     "vsub.x $vf5, $vf5, $vf6\n"
                     "qmfc2 $2, $vf5\n"
                     "mtc1 $2, %0" : "=f"(value) : : "$2");
    return value;
}

void RotTransPers(int *screen, f32 *world)
{
    __asm__ volatile("lqc2 $vf1, 0(%2)\n"
                     "lqc2 $vf2, 16(%2)\n"
                     "lqc2 $vf3, 32(%2)\n"
                     "lqc2 $vf4, 48(%2)\n"
                     "lqc2 $vf5, 0(%1)\n"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n"
                     "vmadday.xyzw ACC, $vf2, $vf5y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
                     "vmaddw.xyzw $vf8, $vf4, $vf0w\n"
                     "vdiv Q, $vf0w, $vf8w\n"
                     "vwaitq\n"
                     "vmulq.xyzw $vf8, $vf8, Q\n"
                     "vftoi4.xyzw $vf8, $vf8\n"
                     "sqc2 $vf8, 0(%0)" : : "r"(screen), "r"(world), "r"(CamWork.worldScreen));
}

void RotTransPers3(int *screen, f32 *world)
{
    __asm__ volatile("lqc2 $vf1, 0(%2)\n"
                     "lqc2 $vf2, 16(%2)\n"
                     "lqc2 $vf3, 32(%2)\n"
                     "lqc2 $vf4, 48(%2)\n"
                     "lqc2 $vf5, 0(%1)\n"
                     "lqc2 $vf6, 16(%1)\n"
                     "lqc2 $vf7, 32(%1)\n"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n"
                     "vmadday.xyzw ACC, $vf2, $vf5y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
                     "vmaddw.xyzw $vf8, $vf4, $vf0w\n"
                     "vmulax.xyzw ACC, $vf1, $vf6x\n"
                     "vmadday.xyzw ACC, $vf2, $vf6y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf6z\n"
                     "vmaddw.xyzw $vf9, $vf4, $vf0w\n"
                     "vdiv Q, $vf0w, $vf8w\n"
                     "vmulax.xyzw ACC, $vf1, $vf7x\n"
                     "vmadday.xyzw ACC, $vf2, $vf7y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf7z\n"
                     "vmaddw.xyzw $vf10, $vf4, $vf0w\n"
                     "vwaitq\n"
                     "vmulq.xyzw $vf8, $vf8, Q\n"
                     "vdiv Q, $vf0w, $vf9w\n"
                     "vwaitq\n"
                     "vftoi4.xyzw $vf8, $vf8\n"
                     "vmulq.xyzw $vf9, $vf9, Q\n"
                     "vdiv Q, $vf0w, $vf10w\n"
                     "vwaitq\n"
                     "vftoi4.xyzw $vf9, $vf9\n"
                     "vmulq.xyzw $vf10, $vf10, Q\n"
                     "vftoi4.xyzw $vf10, $vf10\n"
                     "sqc2 $vf8, 0(%0)\n"
                     "sqc2 $vf9, 16(%0)\n"
                     "sqc2 $vf10, 32(%0)" : : "r"(screen), "r"(world), "r"(CamWork.worldScreen));
}

void RotTransPers4(int *screen, f32 *world)
{
    __asm__ volatile("lqc2 $vf1, 0(%2)\n"
                     "lqc2 $vf2, 16(%2)\n"
                     "lqc2 $vf3, 32(%2)\n"
                     "lqc2 $vf4, 48(%2)\n"
                     "lqc2 $vf5, 0(%1)\n"
                     "lqc2 $vf6, 16(%1)\n"
                     "lqc2 $vf7, 32(%1)\n"
                     "lqc2 $vf8, 48(%1)\n"
                     "vmulax.xyzw ACC, $vf1, $vf5x\n"
                     "vmadday.xyzw ACC, $vf2, $vf5y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
                     "vmaddw.xyzw $vf9, $vf4, $vf0w\n"
                     "vdiv Q, $vf0w, $vf9w\n"
                     "vmulax.xyzw ACC, $vf1, $vf6x\n"
                     "vmadday.xyzw ACC, $vf2, $vf6y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf6z\n"
                     "vmaddw.xyzw $vf10, $vf4, $vf0w\n"
                     "vmulax.xyzw ACC, $vf1, $vf7x\n"
                     "vmadday.xyzw ACC, $vf2, $vf7y\n"
                     "vmulq.xyzw $vf9, $vf9, Q\n"
                     "vdiv Q, $vf0w, $vf10w\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf7z\n"
                     "vmaddw.xyzw $vf11, $vf4, $vf0w\n"
                     "vmulax.xyzw ACC, $vf1, $vf8x\n"
                     "vftoi4.xyzw $vf9, $vf9\n"
                     "vmadday.xyzw ACC, $vf2, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf4, $vf0w\n"
                     "vmulq.xyzw $vf10, $vf10, Q\n"
                     "sqc2 $vf9, 0(%0)\n"
                     "vdiv Q, $vf0w, $vf11w\n"
                     "vwaitq\n"
                     "vftoi4.xyzw $vf10, $vf10\n"
                     "vmulq.xyzw $vf11, $vf11, Q\n"
                     "vdiv Q, $vf0w, $vf12w\n"
                     "vwaitq\n"
                     "vftoi4.xyzw $vf11, $vf11\n"
                     "sqc2 $vf10, 16(%0)\n"
                     "sqc2 $vf11, 32(%0)\n"
                     "vmulq.xyzw $vf12, $vf12, Q\n"
                     "vftoi4.xyzw $vf12, $vf12\n"
                     "sqc2 $vf12, 48(%0)" : : "r"(screen), "r"(world), "r"(CamWork.worldScreen));
}

void capVu0UnitRotMatrixZ(f32 (*out)[4], f32 angle)
{
    __asm__ volatile("mtc1 $0, $f0\n"
                     "c.lt.s %1, $f0\n"
                     "li.s $f0, 1.57079637\n"
                     "bc1f 1f\n"
                     "add.s %1, $f0, %1\n"
                     "addiu $7, $0, 1\n"
                     "j capVu0UnitRotMatrixZ_calc\n"
                     "1:\n"
                     "sub.s %1, $f0, %1\n"
                     "daddu $7, $0, $0\n"
                     "capVu0UnitRotMatrixZ_calc:\n"
                     "mfc1 $8, %1\n"
                     "qmtc2 $8, $vf6\n"
                     "daddu $6, $31, $0\n"
                     "jal capVu0ecossin\n"
                     "daddu $31, $6, $0\n"
                     "vmove.xyzw $vf6, $vf5\n"
                     "vmove.xyzw $vf7, $vf5\n"
                     "vmove.xyzw $vf9, $vf0\n"
                     "vsub.xyz $vf9, $vf9, $vf9\n"
                     "vmr32.xyzw $vf8, $vf9\n"
                     "vsub.zw $vf4, $vf4, $vf4\n"
                     "vaddx.y $vf6, $vf5, $vf4x\n"
                     "vaddy.x $vf6, $vf5, $vf4y\n"
                     "vsubx.x $vf7, $vf5, $vf4x\n"
                     "vaddy.y $vf7, $vf5, $vf4y\n"
                     "sqc2 $vf6, 0(%0)\n"
                     "sqc2 $vf7, 16(%0)\n"
                     "sqc2 $vf8, 32(%0)\n"
                     "sqc2 $vf9, 48(%0)" : : "r"(out), "f"(angle) : "$6", "$7", "$8", "$9", "$f0");
}

void capVu0UnitRotMatrixX(f32 (*out)[4], f32 angle)
{
    __asm__ volatile("mtc1 $0, $f0\n"
                     "c.lt.s %1, $f0\n"
                     "li.s $f0, 1.57079637\n"
                     "bc1f 1f\n"
                     "add.s %1, $f0, %1\n"
                     "addiu $7, $0, 1\n"
                     "j capVu0UnitRotMatrixX_calc\n"
                     "1:\n"
                     "sub.s %1, $f0, %1\n"
                     "daddu $7, $0, $0\n"
                     "capVu0UnitRotMatrixX_calc:\n"
                     "mfc1 $8, %1\n"
                     "qmtc2 $8, $vf6\n"
                     "daddu $6, $31, $0\n"
                     "jal capVu0ecossin\n"
                     "daddu $31, $6, $0\n"
                     "vmove.xyzw $vf6, $vf5\n"
                     "vmove.xyzw $vf7, $vf5\n"
                     "vmove.xyzw $vf8, $vf5\n"
                     "vmove.xyzw $vf9, $vf5\n"
                     "vaddw.x $vf6, $vf5, $vf0w\n"
                     "vaddw.w $vf9, $vf5, $vf0w\n"
                     "vsub.zw $vf4, $vf4, $vf4\n"
                     "vaddx.z $vf7, $vf5, $vf4x\n"
                     "vaddy.y $vf7, $vf5, $vf4y\n"
                     "vsubx.y $vf8, $vf5, $vf4x\n"
                     "vaddy.z $vf8, $vf5, $vf4y\n"
                     "sqc2 $vf6, 0(%0)\n"
                     "sqc2 $vf7, 16(%0)\n"
                     "sqc2 $vf8, 32(%0)\n"
                     "sqc2 $vf9, 48(%0)" : : "r"(out), "f"(angle) : "$6", "$7", "$8", "$9", "$f0");
}

void capVu0UnitRotMatrixY(f32 (*out)[4], f32 angle)
{
    __asm__ volatile("mtc1 $0, $f0\n"
                     "c.lt.s %1, $f0\n"
                     "li.s $f0, 1.57079637\n"
                     "bc1f 1f\n"
                     "add.s %1, $f0, %1\n"
                     "addiu $7, $0, 1\n"
                     "j capVu0UnitRotMatrixY_calc\n"
                     "1:\n"
                     "sub.s %1, $f0, %1\n"
                     "daddu $7, $0, $0\n"
                     "capVu0UnitRotMatrixY_calc:\n"
                     "mfc1 $8, %1\n"
                     "qmtc2 $8, $vf6\n"
                     "daddu $6, $31, $0\n"
                     "jal capVu0ecossin\n"
                     "daddu $31, $6, $0\n"
                     "vmove.xyzw $vf6, $vf5\n"
                     "vmove.xyzw $vf7, $vf5\n"
                     "vmove.xyzw $vf8, $vf5\n"
                     "vmove.xyzw $vf9, $vf5\n"
                     "vaddw.y $vf7, $vf5, $vf0w\n"
                     "vaddw.w $vf9, $vf5, $vf0w\n"
                     "vsub.zw $vf4, $vf4, $vf4\n"
                     "vsubx.z $vf6, $vf5, $vf4x\n"
                     "vaddy.x $vf6, $vf5, $vf4y\n"
                     "vaddx.x $vf8, $vf5, $vf4x\n"
                     "vaddy.z $vf8, $vf5, $vf4y\n"
                     "sqc2 $vf6, 0(%0)\n"
                     "sqc2 $vf7, 16(%0)\n"
                     "sqc2 $vf8, 32(%0)\n"
                     "sqc2 $vf9, 48(%0)" : : "r"(out), "f"(angle) : "$6", "$7", "$8", "$9", "$f0");
}

f32 capVu0SquareMag(f32 *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

void capVu0MakeRotMatrix(f32 (*out)[4], f32 *angle, ROT_ORDER order)
{
    MTX x;
    MTX y;
    MTX z;

    sceVu0UnitMatrix(x);
    sceVu0UnitMatrix(y);
    sceVu0UnitMatrix(z);
    sceVu0RotMatrixX(x, x, angle[0]);
    sceVu0RotMatrixY(y, y, angle[1]);
    sceVu0RotMatrixZ(z, z, angle[2]);
    switch (order) {
    case ROT_ORDER_XYZ:
        capVu0MulMatrix2(out, z, y);
        capVu0MulMatrix2(out, out, x);
        break;
    case ROT_ORDER_XZY:
        capVu0MulMatrix2(out, y, z);
        capVu0MulMatrix2(out, out, x);
        break;
    case ROT_ORDER_YXZ:
        capVu0MulMatrix2(out, z, x);
        capVu0MulMatrix2(out, out, y);
        break;
    case ROT_ORDER_YZX:
        capVu0MulMatrix2(out, x, z);
        capVu0MulMatrix2(out, out, y);
        break;
    case ROT_ORDER_ZXY:
        capVu0MulMatrix2(out, y, x);
        capVu0MulMatrix2(out, out, z);
        break;
    case ROT_ORDER_ZYX:
        capVu0MulMatrix2(out, x, y);
        capVu0MulMatrix2(out, out, z);
        break;
    case ROT_ORDER_NONE:
    default:
        sceVu0UnitMatrix(out);
        break;
    }
}

void capVu0MakeTransMatrix(f32 (*out)[4], f32 *trans)
{
    sceVu0UnitMatrix(out);
    out[3][0] = trans[0];
    out[3][1] = trans[1];
    out[3][2] = trans[2];
    out[3][3] = 1.0f;
}

void capVu0MakeScaleMatrix(f32 (*out)[4], f32 *scale)
{
    sceVu0UnitMatrix(out);
    out[0][0] = scale[0];
    out[1][1] = scale[1];
    out[2][2] = scale[2];
}

/* The same factors as in sinTbl */
f32 ecossinTbl[4] __attribute__((aligned(16))) = { 2.601887e-06f, -0.00019807414f, 0.0083330255f, -0.16666657f };
