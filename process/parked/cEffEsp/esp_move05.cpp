/* esp_move05__8cEFF_ESP, 272 bytes, 97.1%: one instruction is missing.
   Stuck: the game keeps the copy `carrier = owner` behind the loop (`daddu v1,a0`) and reads pos through it, ours reads through owner and drops the copy.
   Excluded: the loop as an inline function (five forms, returning the object, its pos or its height), while / for / do, carrier used again
   for `pos[1] =` (then the loop itself changes), permute.py (9,500 versions).
   Also excluded: a second variable for the ground, carrier read twice, early returns, both declared outside (45 forms): each second read of
   `->pos[1]` behind the `if` takes the `b` out of the loop. Next idea: something behind the loop that keeps carrier alive over the `if` without a trace. */
/* The ground is where obj stands, or what carries it over all steps. */
void cEFF_ESP::esp_move05()
{
    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
        boundNum = 0;
    } else {
        cObj *owner = obj;
        if (owner) {
            cObj *carrier = cObj::get_pParentObj(owner);
            while (carrier) {
                owner = carrier;
                carrier = cObj::get_pParentObj(carrier);
            }
            carrier = owner;
            f32 y = carrier->pos[1];
            if (pos[1] < y) {
                boundNum++;
                pos[1] = y;
                if (boundNum == 3)
                    beFlg |= EFF_BE_END;
                spd[1] *= -0.6f;
                spd[0] *= 0.8f;
                spd[2] *= 0.8f;
            }
        }
    }
}
