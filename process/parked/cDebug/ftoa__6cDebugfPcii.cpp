/* 98.4%, only registers at 4 places: `work` gets $f0 in the loop that rounds up, needs $f12 (then 10.0f has $f0 as in the game). With `goto end` in place
   of the three last `return text;` all $s registers are right; the first one, in the loop that fills, must stay a `return`.
   $f12 is a preference: a copy between `work` and $f12 must still exist when registers are given out, but `combine` joins `work = value / unit` with the
   argument of the conversion. Excluded: one or two variables, `(u32)work` in a variable, in the condition of the loop, `work = value * unit` for rest,
   value and work exchanged with `work = value` at the top. Also excluded: an own variable for the rounding, `work = value; work /= unit;`, the whole number in a variable,
   5.535 as a double, `value = work + value`, inline functions for the conversion and the rounding (that one: 248 instructions), 4,500 versions of permute.py.
   lreg.py --flags "-O2": the $s registers and $f20 are right, `work` is no saved one and is not in its list. Next idea: what keeps that copy. */
char *cDebug::ftoa(f32 value, char *fill, int width, int digits)
{
    char high[FTOA_SIZE];
    char low[FTOA_SIZE];
    int i;

    memset(text, 0, FTOA_SIZE);
    if (width >= FTOA_SIZE)
        width = FTOA_SIZE;
    memset(high, 0, FTOA_SIZE);
    memset(low, 0, FTOA_SIZE);

    int sign;
    if (value < 0.0f) {
        sign = -1;
        value = -value;
    } else {
        sign = 1;
    }
    int minusNum = sign < 0 ? 1 : 0;
    f32 work = 5.535f; /* rounds up */
    for (i = 0; i < digits + 1; i++)
        work /= 10.0f;
    value += work;

    int highNum = 0;
    u32 unit = 1;
    while (1) {
        work = value / unit;
        if ((u32)work == 0)
            break;
        unit *= 10;
        highNum++;
    }
    if (highNum == 0)
        highNum = 1;
    unit = 1;
    for (i = 0; i < digits; i++)
        unit *= 10;
    u32 rest = (u32)(value * unit);
    for (i = 0; i < highNum - 1; i++)
        unit *= 10;
    for (i = 0; i < highNum; i++) {
        u32 digit;
        if (rest == 0)
            digit = 0;
        else
            digit = rest / unit;
        high[i] = digit + '0';
        rest -= unit * digit;
        unit /= 10;
    }
    for (i = 0; i < digits; i++) {
        u32 digit;
        if (rest == 0)
            digit = 0;
        else
            digit = rest / unit;
        low[i] = digit + '0';
        rest -= unit * digit;
        unit /= 10;
    }

    int fillNum = 0;
    if (fill) {
        int num = highNum + digits;
        int other = minusNum + 1; /* the point and the minus */
        if (width >= num + other) {
            int last = width - 1;
            fillNum = last - num;
        }
    }
    i = 0;
    if (sign < 0) {
        text[0] = '-';
        i = 1;
    }
    for (; i < fillNum; i++) {
        if (i >= FTOA_SIZE)
            return text;
        text[i] = *fill;
    }
    int j;
    for (j = 0; j < highNum; j++) {
        if (i >= FTOA_SIZE)
            goto end;
        text[i++] = high[j];
    }
    if (i >= FTOA_SIZE)
        goto end;
    text[i++] = '.';
    if (digits == 0) {
        text[i] = '0';
    } else {
        for (j = 0; j < digits; j++) {
            if (i >= FTOA_SIZE)
                goto end;
            text[i++] = low[j];
        }
    }
end:
    return text;
}
