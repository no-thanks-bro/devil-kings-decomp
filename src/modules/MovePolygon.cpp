/* The glow of a menu cursor: a copy of the image that grows and fades out again and again. */
#include "MovePolygon.h"
#include "cIdPoly4FT.h"

void MovePolygon::set_Poly(cIdPoly4FT *poly_)
{
    if (poly)
        end_Poly();
    poly = poly_;
    poly->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    poly->GetRgba(rgba);
    wait = 0;
    if (!poly->IsDraw())
        poly->DrawOn();
}

void MovePolygon::move_Poly()
{
    VEC nowXywh;
    VEC nowRgba;

    if (poly == NULL)
        return;
    if (wait > 0) {
        wait--;
        return;
    }
    poly->get_XYWH(nowXywh, NULL, NULL, NULL, NULL, NULL);
    nowXywh[2] += 10.0f;
    nowXywh[3] += 3.5f;
    poly->GetRgba(nowRgba);
    nowRgba[3] -= 15.0f;
    if (nowRgba[3] < 0.0f) {
        nowRgba[3] = 100.0f;
        wait = 50;
        copyVec(nowXywh, xywh);
    }
    poly->SetRgba(nowRgba);
    poly->set_XYWH(nowXywh, NULL, NULL, -1, -1, -1);
}

/* Restores the original position, size and colour of the image and hides it. */
void MovePolygon::end_Poly()
{
    if (poly) {
        poly->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        poly->SetRgba(rgba);
        wait = 0;
        if (poly->IsDraw() == 1)
            poly->DrawOff();
        poly = NULL;
    }
}
