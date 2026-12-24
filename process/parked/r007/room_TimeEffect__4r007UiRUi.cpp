/* 94.44%, 35 instructions of 36: a copy is missing, `daddu $v0, $v1, $zero` in front of `addiu $v1, $v0, 0xE6` (first `if`).
 * Stuck: cse.c replaces `now` by `time`, which holds the same load; in the game `now` stays a register of its own.
 * Excluded: `now` declared or set in other places, used again later (as `ret`), int/u32/u64/s16, the sum in two steps. permute.py finds 97.22% with
 * `s16 now` (`lh` in place of the copy), which cuts the number and is not the original.
 * Next: an inline function that returns the frame, or a longer life of `now` that does not take the register of `ret`. */
int r007::room_TimeEffect(u32 no, u32 &frame)
{
    u32 now;
    u32 time = gameFrame;

    if (no & 0x200) {
        now = gameFrame;
        time = now + 230;
    }
    if (no & 0x400) {
        now = gameFrame;
        time = now + 460;
    }
    if (time % 690 == 0)
        frame = GameRnd() + 10;
    int ret = frame == 1;
    if (frame)
        frame--;
    return ret;
}
