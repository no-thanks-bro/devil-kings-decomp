/* 75.6%, 451 instructions for 447; everything else in src/cEm24.cpp matches.
 * Stuck: the constructor of data.atk. Ours keeps the address of data.atk in $s0 over the call of memset and stores
 * through it, the original stores to 0x54($sp)... directly, exactly as both do for `work`. In arrow_atk_set() of the
 * same file (data at 0($sp)) the original does it with the register too, and that matches.
 * `MTX mat; ATK_CK_WORK atk;` as two variables in place of `data` (cast in the call) gives all 447 instructions, only
 * the stack places of the second and third case are others (0x40 more), so `data` is one variable of 0x80 bytes.
 * Excluded: the place of `to` and `data` (function, case, if), an inline function for the whole shot, references and
 * pointers to data.atk, `data = TOBI_ATTACK_DATA()`, the order of the stores, 4 minutes of permute.py.
 * Next idea: another constructor of TOBI_ATTACK_DATA (its owner is cTobiBase / cTobiCtrl, not written yet), checked
 * against cEm18, cEm02 and arrow_atk_set(), which match with the one that the compiler makes.
 */
/* Returns whether it has thrown them all. */
int cEm24::bomb_atk_set()
{
    u8 sum = 0;

    switch (bombStep) {
    case BOMB_SELECT: {
        timer2 = 0;
        u32 rnd = GameRnd();
        for (int i = 0; i < BOMB_TYPE_NUM; i++) {
            sum += Em24_Bomb_type_tbl[i];
            if (i == BOMB_TYPE_NUM - 1 || rnd < sum) {
                bombStep = i + 1;
                break;
            }
        }
        bombNo = 0;
        break;
    }
    case BOMB_AROUND:
        if (timer2 == 0) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, 8);
            if (tobiNo != -1) {
                VEC to;
                TOBI_ATTACK_DATA data;
                sceVu0ApplyMatrix(to, getWMat2()[0], Em24_TargetPos_0[bombNo & 7]);
                ATK_CK_WORK work;
                work.range = 4.0f;
                work.power = 800.0f;
                work.type = ATK_CK_WORK::ATK_TYPE_ROOM;
                work.flag = ATK_CK_WORK::ATK_FLAG_01 | ATK_CK_WORK::ATK_FLAG_08;
                work.kind = ATK_CK_WORK::ATK_KIND_2;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_WEP010;
                work.gauge = 0;
                work.no = 0;
                data.atk = work;
                copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                tobiNo = -1;
            }
            timer2 = 20;
            bombNo++;
        } else {
            timer2--;
        }
        if (bombNo >= 16)
            bombStep = BOMB_END;
        break;
    case BOMB_FOUR:
        if (timer2 == 0) {
            for (int i = 0; i < 4; i++) {
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, 8);
                if (tobiNo != -1) {
                    VEC to;
                    TOBI_ATTACK_DATA data;
                    sceVu0ApplyMatrix(to, getWMat2()[0], Em24_TargetPos_1[bombNo & 7]);
                    ATK_CK_WORK work;
                    work.range = 4.0f;
                    work.power = 800.0f;
                    work.type = ATK_CK_WORK::ATK_TYPE_ROOM;
                    work.flag = ATK_CK_WORK::ATK_FLAG_01 | ATK_CK_WORK::ATK_FLAG_08;
                    work.kind = ATK_CK_WORK::ATK_KIND_2;
                    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                    work.se = ATK_CK_WORK::ATK_SE_WEP010;
                    work.gauge = 0;
                    work.no = 0;
                    data.atk = work;
                    copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                    TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                    tobiNo = -1;
                }
                bombNo++;
            }
            timer2 = 40;
        } else {
            timer2--;
        }
        if (bombNo >= 16)
            bombStep = BOMB_END;
        break;
    case BOMB_MANY:
        if (timer2 == 0) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, 8);
            if (tobiNo != -1) {
                VEC to;
                TOBI_ATTACK_DATA data;
                sceVu0ApplyMatrix(to, getWMat2()[0], Em24_TargetPos_2[bombNo % 10u]);
                ATK_CK_WORK work;
                work.range = 4.0f;
                work.power = 800.0f;
                work.type = ATK_CK_WORK::ATK_TYPE_ROOM;
                work.flag = ATK_CK_WORK::ATK_FLAG_01 | ATK_CK_WORK::ATK_FLAG_08;
                work.kind = ATK_CK_WORK::ATK_KIND_2;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_WEP010;
                work.gauge = 0;
                work.no = 0;
                data.atk = work;
                copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                tobiNo = -1;
            }
            timer2 = 20;
            bombNo++;
        } else {
            timer2--;
        }
        if (bombNo >= 30)
            bombStep = BOMB_END;
        break;
    case BOMB_END:
        bombStep = BOMB_SELECT;
        return 1;
    }
    return 0;
}
