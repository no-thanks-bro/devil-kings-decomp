/* set_Prof_Voice__8cGallery: 60.26% (78 of 78 instructions, the same operations in other registers); 65.38% with `(one / 8) * 0.0625f` and
   `(one % 8) * 0.125f` in place of column1 and line1. The quotient `ten / 8` gets $a2, needs $t1; the remainder of 10 gets $a3, needs $a2.
   The game converts to float in the order column of ten, line of one, line of ten, column of one.
   Excluded: an s8 or int local for voiceNo + 1, one in front of ten, int one.
   Next idea: all four without locals, as `rowNo[i] / 6` in change_Draw_Stage, which matched that way. */
void cGallery::set_Prof_Voice()
{
    VEC uv10;
    VEC uv1;
    s8 ten = (voiceNo + 1) / 10;
    s8 one = (voiceNo + 1) % 10;

    s8 column = ten / 8;
    s8 line = ten % 8;
    uv10[0] = column * 0.0625f + 0.8671875f;
    uv10[1] = line * 0.125f + 0.0f;
    uv10[2] = uv10[0] + 0.0625f;
    uv10[3] = uv10[1] + 0.125f;
    s8 column1 = one / 8;
    s8 line1 = one % 8;
    uv1[0] = column1 * 0.0625f + 0.8671875f;
    uv1[1] = line1 * 0.125f + 0.0f;
    uv1[2] = uv1[0] + 0.0625f;
    uv1[3] = uv1[1] + 0.125f;
    poly[PROFILE_POLY_VOICE_NO_10]->SetUV(uv10);
    poly[PROFILE_POLY_VOICE_NO_1]->SetUV(uv1);
}
