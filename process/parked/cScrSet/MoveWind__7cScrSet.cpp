/* 88.32%, one instruction too many in case STATE_NORMAL or before it. Not tried further. */
void cScrSet::MoveWind()
{
    SCR_WIND *w = &wind;
    f32 angle = w->step * w->phase;

    switch (w->state) {
    case SCR_WIND::STATE_START:
        w->now[0] = 0.0f;
    case SCR_WIND::STATE_NORMAL:
        w->power = wind.stagePower * 1.6f * 0.125f;
        w->speed = (int)((int)(wind.stageSpeed * 4.0f) * 0.75f);
        w->step = 1.0f;
        w->dir[0] = 1.0f;
        w->dir[1] = 0.0f;
        w->dir[2] = 0.0f;
        w->dir[3] = 1.0f;
        w->now[0] = w->power * sinf(RAD(angle));
        w->phase += w->speed;
        if (angle > 360.0f)
            w->phase = 0;
        break;
    case SCR_WIND::STATE_GUST_START:
        w->now[0] = w->dir[0] * (w->power * sinf(RAD(angle)));
        w->phase += w->speed;
        if (angle >= 90.0f) {
            w->base[0] = w->now[0];
            w->phase = 180;
            w->power = wind.stagePower * 1.6f * 0.125f;
            w->speed = (int)(wind.stageSpeed * 4.0f) * 4;
            w->state = SCR_WIND::STATE_GUST;
        }
        break;
    case SCR_WIND::STATE_GUST:
        w->now[0] = w->dir[0] * w->power * sinf(RAD(angle)) + w->base[0];
        w->phase += w->speed;
        if (angle > 360.0f) {
            w->power *= 0.8f;
            w->phase = 0;
            w->count++;
            if (w->count == 5) {
                w->phase = 90;
                w->power = wind.stagePower * 1.6f;
                w->speed = (int)((int)(wind.stageSpeed * 4.0f) * 0.25f);
                w->state = SCR_WIND::STATE_GUST_END;
            }
        }
        break;
    case SCR_WIND::STATE_GUST_END:
        w->now[0] = w->dir[0] * (w->power * sinf(RAD(angle)));
        w->phase += w->speed;
        if (angle > 180.0f)
            w->state = SCR_WIND::STATE_NORMAL;
        break;
    }
}
