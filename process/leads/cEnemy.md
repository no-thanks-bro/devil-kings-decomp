cEnemyHuman: emBaseFlg (EMBASE_FLG) is what older notes call emflg2; dm (DAMAGE_WORK, Damage.h) is the hit it took, ATK_CK_WORK the hit as it is dealt, ATK_PARAM how one flies.
A test of two bits of one flag word stays two tests only through the pointer (`*getEmflg() & A`); check_EmPl() and setHp() are written that way.
Two arms calling a function with another constant (HEAP_PLAYER / HEAP_EM_PLAYER) are an if/else with two calls, not `?:`. A copy the compiler joins survives when the variable is set twice (`u32 base = 0;`, then in the loop).
