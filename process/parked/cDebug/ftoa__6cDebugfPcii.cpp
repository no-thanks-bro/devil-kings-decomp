/* 87.4%. `work` gets $f0 in the first loop, needs $f12; `digits` gets $s3, needs $s2 (this: the other way round);
   the test of `fill` has one jump more. Excluded: a loop with the quotient written out in its condition.
   Next idea: what gives `work` its preference for $f12, the argument of the conversion to unsigned. */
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
            return text;
        text[i++] = high[j];
    }
    if (i >= FTOA_SIZE)
        return text;
    text[i++] = '.';
    if (digits == 0) {
        text[i] = '0';
    } else {
        for (j = 0; j < digits; j++) {
            if (i >= FTOA_SIZE)
                break;
            text[i++] = low[j];
        }
    }
    return text;
}
