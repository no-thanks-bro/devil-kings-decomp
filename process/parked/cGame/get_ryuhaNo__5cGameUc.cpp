/* 98.68%, one instruction: in the branch without a skill the game copies the value it has read (move $v0, $a0), ours loads
   the constant (li $v0, 0xFF): the compiler knows there that ryuha is 255 and puts the constant in.
   Excluded: return, ?:, if / else and switch, with u8, int and u32 for ryuha and for the return type; the parameter used again.
   The return type is int: cRoom::dllLoad cuts the value to u8 itself. Also excluded: the value in a second variable, the result
   in one variable, a second read of the member.
   The constant goes in during the first pass "cse", which follows the jump to the branch. Also excluded: u16 and s16 for the return type and
   the variable, a reference or pointer to the member, < and >= RYUHA_NONE (slti), the test in an inline function with bool (xori), an empty loop
   at five places (the second pass puts the constant in). `if (ryuha != RYUHA_NONE) ryuha = table; return ryuha;` keeps the copy, but
   joins the two returns (75 instructions).
   Next idea: the value returned is another one than the value compared, for example a small inline getter for the skill (the
   header has set_ryuhaNo(u8, u8), whose body is not written yet), or a second read that the compiler joins later.
   Five more forms compiled: while (ryuha != NONE) return table; (u8 and int), for (;;) with break 94.7%, switch with default first 96.1%,
   do { if (NONE) break; return table; } while (0) 15.8% (other registers). The dumps of the while and the do form: the first pass "jump"
   turns the test round, the block without a skill then follows the test directly and "cse" puts 255 in.
   From knowledge of the compiler, not tested: cse should not know the value if the label of that block has two jumps to it (or no barrier in
   front) in both cse passes. So look for a second test that is gone only after cse2.
   Next idea, written but not compiled: int ryuha; if (ryuha < 0 || ryuha == RYUHA_NONE) return ryuha; return table;  and the same with
   ryuha >= 0 && ryuha != RYUHA_NONE in both orders and as ?: (combine may drop the test < 0 of a value read with lbu). */
int cGame::get_ryuhaNo(u8 no)
{
    const u8 ryuhaTbl[22][RYUHA_MAX] = {
        { 0, 1, 2, 3, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 1, 2, 3, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 2, 1, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 1, 2, 3, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 3, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 1, 2, 3, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 3, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF },
        { 1, 2, 3, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 3, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 3, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 1, 2, 3, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }
    };
    u8 ryuha = data.player[selectPlayerNo].ryuha[no];

    return ryuha != RYUHA_NONE ? ryuhaTbl[selectPlayerNo][ryuha] : ryuha;
}
