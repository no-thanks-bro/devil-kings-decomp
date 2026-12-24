/* cCamera::set_motion_frame(u16), 138 instructions, all the same operations, 55%: order and registers.
   Stuck: which reads of motionPadding become copies of the one before. The game has the pairs x/y, z/target x, target y/target z,
   then roll and fov alone (lhu $t3 + daddu $t4, ...); ours has x alone, then y/z, target x/y, target z/roll. So one more read is
   scheduled before the first `sw` into track[] in the game. The registers (file in $a3, no in $t0) follow from it.
   Excluded: inline functions with a pointer or reference (144 instructions), order of the eight statements track[i] / p<i>,
   pointers made just before their use, the padding in a local, types of num, permute.py for 6 minutes (65%, unnatural).
   Also excluded (162 forms): one cursor for all lists, cursors in an array, num as u16 / int, value as f32 *, the cursor walking by itself, offsets in locals,
   early return, `no` scaled by hand. One cursor gives 57.9% (two instructions more). The rest of cCamera.cpp matches, its data too.
   How the pairs come about: all eight reads are still there up to the first scheduling; two with no store between them become a read and a copy
   afterwards. In the game the first read of motionPadding comes in front of the read of file->track[0], here behind it. So there something that
   track[0] needs stood in this block and is gone at the end. Proof: with `file = *(CAMERA_MOTION *volatile *)&motion;` at the top of the
   inner block the first pair is x/y as in the game (with one instruction too many, so it is no solution).
   Excluded with that: motion read again as a member at every place, before and after the two vectors and motionFirstFrame (22 forms: the
   compiler finds the first read again), an empty loop at five places.
   Next idea: what makes the compiler forget the first read of motion: a store through a pointer or an inline function between the two.
   From reading the assembly only, nothing compiled: the second value may also be a copy of file, not a read, that ends in the same register
   ($a3) and so disappears after the first scheduling; look for a second variable for the file that cse does not replace. */
#define DEGREE (180.0f / PI)

int cCamera::set_motion_frame(u16 frame)
{
    VEC motionPos = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC motionTarget = {0.0f, 0.0f, 0.0f, 1.0f};
    CAMERA_MOTION *file = (CAMERA_MOTION *)motion;
    u16 no = frame - motionFirstFrame;

    if (!file)
        return 1;
    if (frame < motionFrameNum) {
        u32 track[CAMERA_MOTION::TRACK_MAX];
        track[0] = file->track[0];
        track[1] = file->track[1];
        track[2] = file->track[2];
        track[3] = file->track[3];
        u8 *p0 = (u8 *)file + track[0];
        u8 *p1 = (u8 *)file + track[1];
        u8 *p2 = (u8 *)file + track[2];
        u8 *p3 = (u8 *)file + track[3];
        u32 num;
        u16 *list;
        u8 *value;
        num = *(u16 *)p0; list = (u16 *)p0 + 1; value = (u8 *)&list[num]; value += motionPadding; motionPos[0] = ((f32 *)value)[no]; p0 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p0; list = (u16 *)p0 + 1; value = (u8 *)&list[num]; value += motionPadding; motionPos[1] = ((f32 *)value)[no]; p0 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p0; list = (u16 *)p0 + 1; value = (u8 *)&list[num]; value += motionPadding; motionPos[2] = ((f32 *)value)[no]; p0 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p1; list = (u16 *)p1 + 1; value = (u8 *)&list[num]; value += motionPadding; motionTarget[0] = ((f32 *)value)[no]; p1 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p1; list = (u16 *)p1 + 1; value = (u8 *)&list[num]; value += motionPadding; motionTarget[1] = ((f32 *)value)[no]; p1 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p1; list = (u16 *)p1 + 1; value = (u8 *)&list[num]; value += motionPadding; motionTarget[2] = ((f32 *)value)[no]; p1 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p2; list = (u16 *)p2 + 1; value = (u8 *)&list[num]; value += motionPadding; angle[2] = ((f32 *)value)[no]; p2 = (u8 *)&((f32 *)value)[num];
        num = *(u16 *)p3; list = (u16 *)p3 + 1; value = (u8 *)&list[num]; value += motionPadding; fov = ((f32 *)value)[no]; p3 = (u8 *)&((f32 *)value)[num];
        fov = fov * 512.0f / 640.0f * DEGREE;
        set_pos_view(motionPos, motionTarget);
    }
    return 1;
}
