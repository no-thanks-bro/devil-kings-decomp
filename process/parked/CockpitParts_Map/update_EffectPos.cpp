/* update_EffectPos__12cCockpit_Map, 276 bytes, 89.9%: only 4 registers.
   Stuck: the constants of the loop. The game deals out $s4 = 9, $s5 = 4, $s6 = 0x63, $s7 = 3, $fp = 1; here 9, 3, 4, 0x63, 1.
   The later a constant is moved out of the loop, the earlier it gets its register: the game moves them out in the order
   1, 3, 0x63, 4, 9, so the 3 (EFFECT_GOAL) is named between `isUse == 1` and `!= ACTION_END`, though it is compared later.
   Excluded: every order of the three tests, switch, continue, nested tests, one or three reads of kind, more inline
   functions (5 kinds, all mixtures), a pointer that runs along or not.
   Next idea: a use of 3 inside isActive() that the compiler drops after the loop pass. */
void cCockpit_Map::update_EffectPos()
{
    update_NULL();

    cEventPoint *event = eventPoint;
    for (u32 i = 0; i < EVENT_POINT_MAX; i++, event++) {
        if (event->isActive()) {
            if (event->getKind() == EFFECT_WALL || event->getKind() == EFFECT_GOAL || event->getKind() == EFFECT_COUPLE) {
                VEC pos;

                copyVec(pos, event->pos);
                u8 kind = event->getKind();
                resetEffectPosXYWH_index(i, getPosInMap(pos[0], pos[2]), kind);
            }
        }
    }
    setUnitEffects(0, UNIT_MAX);
}
