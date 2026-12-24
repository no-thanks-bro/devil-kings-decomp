#include "caplib.h"
#include "include_asm.h"
#include "libc.h"

INCLUDE_ASM(___symbol_dummy__41_GLOBAL_$N$D__muhon_prog_caplib.cppAVaaaav);

INCLUDE_ASM(capVu0ecossin);

INCLUDE_ASM(Adjust_theta__Ff);

INCLUDE_ASM(capVu0Sqrt__Ff);

INCLUDE_ASM(capVu0Length__FPf);

INCLUDE_ASM(capVu0LengthAB__FPfT0);

INCLUDE_ASM(capVu0UnitVector__FPf);

INCLUDE_ASM(capVu0AddVectorXYZ__FPfN20);

INCLUDE_ASM(capVu0SubVectorXYZ__FPfN20);

INCLUDE_ASM(capVu0NormalizeW__FPfT0);

INCLUDE_ASM(capVu0ScaleVector__FPfT0f);

INCLUDE_ASM(capVu0ScaleVectorXYZ2__FPfT0f);

INCLUDE_ASM(capVu0Sin__Ff);

INCLUDE_ASM(func_00129F40);

INCLUDE_ASM(capVu0Cos__Ff);

INCLUDE_ASM(func_0012A008);

INCLUDE_ASM(capVu0SinCos__FPff);

INCLUDE_ASM(func_0012A0D0);

INCLUDE_ASM(capVu0Atan2__Fff);

f32 capVu0Acos(f32 c)
{
    return atan2f(capVu0Sqrt(1.0f - c * c), c);
}

INCLUDE_ASM(capVu0ITOF12Vector__FPfPi);

INCLUDE_ASM(capVu0FTOI12Vector__FPfPi);

INCLUDE_ASM(capVu0ApplyMatrixXYZ__FPfPA3_fT0);

INCLUDE_ASM(capVu0MulMatrix2__FPA3_fN20);

INCLUDE_ASM(capVu0MulMatrix__FPA3_fN20);

INCLUDE_ASM(capCopyMatrix__FPA3_fT0);

INCLUDE_ASM(Seed_set__Ff);

INCLUDE_ASM(Rand_set1_1__Fv);

INCLUDE_ASM(Rand_set0_1__Fv);

INCLUDE_ASM(Rand_set_sp1_1__Fv);

INCLUDE_ASM(Rand_set_sp0_1__Fv);

INCLUDE_ASM(RotTransPers__FPiPf);

INCLUDE_ASM(RotTransPers3__FPiPf);

INCLUDE_ASM(RotTransPers4__FPiPf);

INCLUDE_ASM(capVu0UnitRotMatrixZ__FPA3_ff);

INCLUDE_ASM(func_0012A728);

INCLUDE_ASM(capVu0UnitRotMatrixX__FPA3_ff);

INCLUDE_ASM(func_0012A7B8);

INCLUDE_ASM(capVu0UnitRotMatrixY__FPA3_ff);

INCLUDE_ASM(func_0012A850);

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
