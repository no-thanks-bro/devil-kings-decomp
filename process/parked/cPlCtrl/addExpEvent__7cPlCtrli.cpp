/* 81.5%, registers at 5 places: the sum gets $v0 and the result of the comparison $v1, the game has them the other way round.
   The sum lives in one basic block, so the local allocator deals it out before the comparison. With the store in both branches
   (if (sum > EXP_MAX) { += ; = EXP_MAX; } else { += ; }) the registers are right, but the store stands behind the branch (96.3%, beql).
   Excluded: locals for sum, limit and exp, references, an inline clamp, a do-while macro. Next: a form where the sum is still
   used in a second block. `= exp + addExpEnemyNum` gives 88.9% (3 registers); permute.py for 5 minutes finds nothing better. addExpEnemy and addExpEvent are the same code. */
void cPlCtrl::addExpEvent(int exp)
{
    Game.get_pRoom()->pCockpit->expCounter.setExp(exp);
    addExpEventNum += exp;
    if (addExpEventNum > EXP_MAX)
        addExpEventNum = EXP_MAX;
}
