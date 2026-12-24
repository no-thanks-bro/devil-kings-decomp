/* 54.1%, order only: the same operations, the original loads center[0], center[1], start[0], start[1] first and the third
   coordinate later. Excluded: every order of a, b, c, with and without names for the parts, 4 * a * c in both groupings
   (48 versions). Next: permute.py from this form; x, y, z as a VEC or through a helper. */
f32 BalltoLine_at_ck(f32 *start, f32 *end, f32 *center, f32 radius)
{
    VEC dir;
    capVu0LengthAB(start, end);
    capVu0SubVectorXYZ(dir, end, start);
    sceVu0Normalize(dir, dir);
    f32 x = start[0] - center[0];
    f32 y = start[1] - center[1];
    f32 z = start[2] - center[2];
    f32 a = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    f32 c = x * x + y * y + z * z - radius * radius;
    f32 b = 2.0f * (dir[0] * x + dir[1] * y + dir[2] * z);
    return b * b - 4.0f * a * c;
}
