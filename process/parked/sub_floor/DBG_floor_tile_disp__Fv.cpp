/* 98.98% (197 of 197 instructions). Stuck: two neighbours stand the other way round at 0x144/0x148:
   the game has "swc1 $f1, 0x30($sp)" (pos[3][0] = x + 10) before "addiu $s1, $s1, 0x10" (out++), ours after it.
   Excluded: out++ after any of the 16 lines of pos, and before or after skip = 0; order of the four corners; x + 10
   and z + 10 in locals; out as u64 *; skip = 0 earlier; row and dark as bool or int; permute.py for 1 minute.
   Settled: row = dark ^ 1 in the outer loop and dark ^ 1 at the end of the inner one (registers $s6, $s7).
   Next: a look at the scheduler's priorities of the two (what else follows from out in this block). */
void DBG_floor_tile_disp()
{
    VEC pos[4];
    VEC color;
    QWORD *out = (QWORD *)SCRATCHPAD;
    u32 row = 0;
    u32 dark;
    u32 skip, i;
    f32 x, z;

    sceDmaSync(CHANNEL_GIF, 0, 0);
    out[0].d[0] = (TILE_NUM * 9 + 1) | DMA_END;
    out[0].d[1] = 0;
    out[1].d[0] = GIF_PRIM_TAG(TILE_NUM, PRIM_TRIANGLE, 9);
    out[1].d[1] = 0x414141410;
    out += 2;
    color[3] = 60.0f;
    for (z = -50.0f; z < 50.0f; z += 10.0f) {
        dark = row;
        row = dark ^ 1;
        for (x = -50.0f; x < 50.0f; x += 10.0f) {
            if (dark)
                color[2] = 128.0f;
            else
                color[2] = 112.0f;
            color[0] = color[1] = color[2];
            out->d[0] = PRIM_TILE;
            out->d[1] = 0;
            out++;
            pos[0][0] = x;
            pos[0][1] = 0.0f;
            pos[0][2] = z;
            pos[0][3] = 1.0f;
            pos[1][0] = x + 10.0f;
            pos[1][1] = 0.0f;
            pos[1][2] = z;
            pos[1][3] = 1.0f;
            pos[2][0] = x;
            pos[2][1] = 0.0f;
            pos[2][2] = z + 10.0f;
            pos[2][3] = 1.0f;
            pos[3][0] = x + 10.0f;
            pos[3][1] = 0.0f;
            pos[3][2] = z + 10.0f;
            pos[3][3] = 1.0f;
            skip = 0;
            for (i = 0; i < 4; i++) {
                sceVu0ApplyMatrix(pos[i], CamWork.worldScreen[0], pos[i]);
                sceVu0FTOI0Vector((int *)out, color);
                out++;
                if (pos[i][3] < 0.0f)
                    skip = 1;
                sceVu0DivVector(pos[i], pos[i], pos[i][3]);
                if (pos[i][0] < 1400.0f || pos[i][0] > 2700.0f)
                    skip = 1;
                if (pos[i][1] < 1500.0f || pos[i][1] > 2600.0f)
                    skip = 1;
                sceVu0FTOI4Vector((int *)out, pos[i]);
                if (skip)
                    out->w[3] |= XYZ_NO_DRAW;
                out++;
            }
            dark = dark ^ 1;
        }
    }
    sceDmaSend(CHANNEL_GIF, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
    sceDmaSync(CHANNEL_GIF, 0, 0);
}

