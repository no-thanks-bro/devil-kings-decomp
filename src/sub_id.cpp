/* Helpers for the images of the menus and the display: groups of images, and numbers made of digits. */
#include "sub_id.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cIdDrawManager.h"
#include "cIdPoly4GT.h"
#include "libc.h"
#include "libgs.h"
#include "sub_mori.h"

cIdPolyGroup::cIdPolyGroup()
{
    for (int i = 0; i < POLY_MAX; i++)
        poly[i] = NULL;
    num = 0;
}

cIdPolyGroup::~cIdPolyGroup()
{
    release();
}

int cIdPolyGroup::set(cIdObject *object)
{
    if (num >= POLY_MAX)
        return 0;
    poly[num] = object;
    num++;
    return 1;
}

void cIdPolyGroup::release()
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i]) {
            grIdDrawManager->ReturnIdObject(poly[i]);
            poly[i] = NULL;
        }
    }
    num = 0;
}

void cIdPolyGroup::drawOn()
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->DrawOn();
    }
}

void cIdPolyGroup::drawOff()
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->DrawOff();
    }
}

void cIdPolyGroup::hide()
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->hide();
    }
}

void cIdPolyGroup::resume()
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->resume();
    }
}

void cIdPolyGroup::setParent(cIdObject *parent)
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->setParent(parent);
    }
}

void cIdPolyGroup::setUpdateFlag(u16 flag)
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->setUpdateFlag(flag);
    }
}

void cIdPolyGroup::update()
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            poly[i]->update();
    }
}

void cIdPolyGroup::setTexManager(cTexManager *texManager)
{
    for (int i = 0; i < POLY_MAX; i++) {
        if (poly[i]) {
            switch (poly[i]->GetKind()) {
            case cIdObject::KIND_4FT:
                ((cIdPoly4FT *)poly[i])->SetTexManager(texManager);
                break;
            case cIdObject::KIND_4GT:
                ((cIdPoly4GT *)poly[i])->SetTexManager(texManager);
                break;
            }
        }
    }
}

cDrawNumber::cDrawNumber()
{
    for (u32 i = 0; i < POLY_MAX; i++)
        poly[i] = NULL;
    texManager = NULL;
    texNo = 0;
    polyNum = 0;
}

cDrawNumber::~cDrawNumber()
{
    release();
    for (u32 i = 0; i < POLY_MAX; i++)
        poly[i] = NULL;
}

int cDrawNumber::init(cTexManager *texManager, u32 texNo, u32 polyNum, u32 width, u32 height, u32 flag, cIdObject *parent, NumTexType texType)
{
    release();
    this->texManager = texManager;
    this->texNo = texNo;
    this->polyNum = polyNum;
    this->width = width;
    this->height = height;
    this->texType = texType;
    this->flag = flag;
    blendType = cIdObject::BLEND_ALPHA;
    if (this->flag & FLAG_MINUS)
        this->polyNum++;
    if (this->flag & FLAG_FLOAT)
        this->polyNum++;
    for (u32 i = 0; i < this->polyNum; i++) {
        poly[i] = grIdDrawManager->ReqIdPoly4FT();
        poly[i]->setParent(parent);
        poly[i]->SetTexManager(this->texManager);
        poly[i]->SetVramInfo(this->texNo);
    }
    space = 0.0f;
    initFrame();
    return 1;
}

void cDrawNumber::release()
{
    for (u32 i = 0; i < POLY_MAX; i++) {
        if (poly[i])
            grIdDrawManager->ReturnIdObject(poly[i]);
        poly[i] = NULL;
    }
    texManager = NULL;
    texNo = 0;
    polyNum = 0;
}

void cDrawNumber::drawOn()
{
    for (u32 i = 0; i < polyNum; i++)
        poly[i]->DrawOn();
}

void cDrawNumber::drawOff()
{
    for (u32 i = 0; i < polyNum; i++)
        poly[i]->DrawOff();
}

void cDrawNumber::hide()
{
    for (u32 i = 0; i < polyNum; i++)
        poly[i]->hide();
}

void cDrawNumber::resume()
{
    for (u32 i = 0; i < polyNum; i++)
        poly[i]->resume();
}

void cDrawNumber::initFrame()
{
    drawOff();
}

/* The part of a texture with 10 digits in a row that shows c; uv: left, top, right, bottom. The second row has , . - *
   / = and (, the third one ). Returns 1 for a digit, otherwise 0, which nobody uses. */
int cDrawNumber::getCharUV_type0(char c, f32 *uv)
{
    VRAM_INFO *info = &Vinfo[texManager->getVinfoNo(texNo)];
    f32 w = (f32)width / info->width;
    f32 h = (f32)height / info->height;
    if (c >= '0' && c <= '9') {
        uv[0] = w * (c - '0');
        uv[1] = h * 0.0f;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        return 1;
    }
    switch (c) {
    case ',':
        uv[0] = w * 0.0f;
        uv[1] = h;
        uv[2] = uv[0] + w * 0.5f;
        uv[3] = uv[1] + h;
        break;
    case '.':
        uv[0] = w;
        uv[1] = h;
        uv[2] = uv[0] + w * 0.5f;
        uv[3] = uv[1] + h;
        break;
    case '-':
        uv[0] = w * 3.0f;
        uv[1] = h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        break;
    case '*':
        uv[0] = w * 4.0f;
        uv[1] = h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        break;
    case '/':
        uv[0] = w * 6.0f;
        uv[1] = h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        break;
    case '=':
        uv[0] = w * 7.0f;
        uv[1] = h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        break;
    case '(':
        uv[0] = w * 9.0f;
        uv[1] = h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        break;
    case ')':
        uv[0] = w * 0.0f;
        uv[1] = h * 2.0f;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        break;
    }
    return 0;
}

int cDrawNumber::getCharUV_type1(char c, f32 *uv)
{
    VRAM_INFO *info = &Vinfo[texManager->getVinfoNo(texNo)];
    f32 w = (f32)width / info->width;
    f32 h = (f32)height / info->height;
    if (c >= '0' && c <= '9') {
        int no = c - '0';
        uv[0] = w * (no % 5);
        uv[1] = h * (no / 5);
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        return 1;
    }
    return 0;
}

f32 cDrawNumber::getValueW_int(int value, f32 scale, int digits)
{
    f32 step = (width + space) * scale;
    f32 w = 0.0f;
    int rest = abs(value);
    rest = MIN(rest, VALUE_MAX);
    int unit = 1;
    int num = 1;
    while (rest >= unit * 10) {
        unit *= 10;
        num++;
    }
    if ((flag & FLAG_MINUS) && value < 0)
        w += step;
    int zero = digits - num;
    zero = MAX(zero, 0);
    w += step * zero;
    while (unit > 0) {
        w += step;
        unit /= 10;
    }
    return w;
}

f32 cDrawNumber::getValueW_float(f32 value, f32 scale, u32 decimals)
{
    f32 step = (width + space) * scale;
    int number = (int)value;
    f32 w = 0.0f;
    w += getValueW_int(number, scale, 0);
    w += step * 0.5f;
    int rest = (int)((value - number) * powf(10.0f, decimals));
    w += getValueW_int(abs(rest), scale, 0);
    return w;
}

f32 cDrawNumber::drawChar(char c, u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, int pri, u32 center)
{
    if (no >= polyNum)
        return 0.0f;

    VEC xywh;
    VEC uv;
    VEC white;
    xywh[0] = x;
    xywh[1] = y;
    xywh[2] = width * scaleX;
    xywh[3] = height * scaleY;
    switch (texType) {
    case NUM_TEX_10:
        getCharUV_type0(c, uv);
        break;
    case NUM_TEX_5:
        getCharUV_type1(c, uv);
        break;
    }
    white[0] = 128.0f;
    white[1] = 128.0f;
    white[2] = 128.0f;
    white[3] = 128.0f;
    poly[no]->set_XYWH(xywh, rgba ? rgba : white, NULL, pri, center, blendType);
    poly[no]->SetUV(uv);
    poly[no]->update();
    poly[no]->DrawOn();
    return xywh[2];
}

f32 cDrawNumber::drawInt(int value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, int pri, bool right, int digits, u32 center, u32 *next, u32 no)
{
    f32 w = 0.0f;
    u32 index = no;
    if (right == true)
        x -= getValueW_int(value, scaleX, digits);
    if (value < 0 && (flag & FLAG_MINUS)) {
        w += drawChar('-', index, x + w, y, scaleX, scaleY, rgba, pri, center);
        index++;
        w += space * scaleX;
    }
    int number = abs(value);
    int unit = 1;
    int num = 1;
    int rest = number;
    while (number >= unit * 10) {
        unit *= 10;
        num++;
    }
    int zero = digits - num;
    for (int i = 0; i < zero; i++) {
        w += drawChar('0', index, x + w, y, scaleX, scaleY, rgba, pri, center);
        index++;
        w += space * scaleX;
    }
    while (unit > 0) {
        number = rest / unit % 10;
        w += drawChar(number + '0', index++, x + w, y, scaleX, scaleY, rgba, pri, center);
        w += space * scaleX;
        unit /= 10;
    }
    if (next)
        *next = index;
    drawNum = index;
    return w;
}

/* With the same slips as cMsgManager::drawFloat(): the width for right leaves out the decimals, and zeros right behind the point
   are not drawn. */
f32 cDrawNumber::drawFloat(f32 value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 decimals, int pri, bool right, u32 center, u32 no)
{
    if (!(flag & FLAG_FLOAT))
        return 0.0f;

    f32 w = 0.0f;
    u32 next = no;
    if (right == true)
        x -= getValueW_float(value, scaleX, 0);
    int number = (int)value;
    u32 first = next;
    w += drawInt(number, x + w, y, scaleX, scaleY, rgba, pri, false, 0, center, &next, first);
    if (decimals) {
        w += drawChar('.', next, x + w, y, scaleX * 0.5f, scaleY, rgba, pri, center);
        next++;
        first = next;
        w += space * scaleX;
        int rest = (int)((value - number) * powf(10.0f, decimals));
        w += drawInt(abs(rest), x + w, y, scaleX, scaleY, rgba, pri, false, 0, center, &next, first);
    }
    return w;
}

cIdPoly4FT *cDrawNumber::getPoly(u32 no)
{
    if (no >= drawNum)
        return NULL;
    u32 back = no + 1;
    return poly[drawNum - back];
}

void cDrawNumber::addCalibrate(u32 no, f32 *xywh, f32 *rgba)
{
    cIdPoly4FT *p = getPoly(no);
    if (p) {
        if (xywh) {
            VEC now;
            p->get_XYWH(now, NULL, NULL, NULL, NULL, NULL);
            now[0] += xywh[0];
            now[1] += xywh[1];
            now[2] = xywh[2];
            now[3] = xywh[3];
            p->set_XYWH(now, NULL, NULL, -1, 0xFFFFFFFF, -1);
        }
        if (rgba)
            p->set_XYWH(NULL, rgba, NULL, -1, 0xFFFFFFFF, -1);
        p->update();
    }
}

void cDrawNumber::addCalibrateALL(f32 *xywh, f32 *rgba)
{
    for (u32 i = 0; i < drawNum; i++)
        addCalibrate(i, xywh, rgba);
}

void UpdateNumbers(PolyData *poly100, PolyData *poly10, PolyData *poly1, int value, f32 *rect, f32 *rgba, f32 step, TEX *tex0, TEX *tex5)
{
    f32 *xywh100 = NULL;
    f32 *xywh10 = NULL;
    int num = 0;

    getNumUV_2(&poly1->ft, getDecimal(value, 0), tex0, tex5);
    copyVec(poly1->rgba, rgba);
    if (IsOverGrade(value, 1) == 1 && poly10) {
        num = 1;
        getNumUV_2(&poly10->ft, getDecimal(value, 1), tex0, tex5);
        xywh10 = poly10->xywh;
        copyVec(poly10->rgba, rgba);
    }
    if (IsOverGrade(value, 2) == 1 && poly100) {
        num = 2;
        getNumUV_2(&poly100->ft, getDecimal(value, 2), tex0, tex5);
        xywh100 = poly100->xywh;
        copyVec(poly100->rgba, rgba);
    }
    Layout3Number(xywh100, xywh10, poly1->xywh, rect[0] - num * (step * 0.5f), rect[1], step, rect[2], rect[3]);
}

f32 *getNumUV(f32 *out, const f32 *uv, int no)
{
    f32 w = (uv[2] - uv[0]) * 0.1f;
    f32 h = uv[3] - uv[1];
    out[0] = uv[0] + w * no;
    out[1] = uv[1];
    out[2] = out[0] + w;
    out[3] = out[1] + h;
    return out;
}

void getNumUV_2(TEX *out, u8 no, TEX *tex0, TEX *tex5)
{
    f32 w, h;
    if (no < 5) {
        w = (tex0->uv[2] - tex0->uv[0]) * 0.2f;
        h = tex0->uv[3] - tex0->uv[1];
        out->uv[0] = tex0->uv[0] + w * no;
        out->uv[1] = tex0->uv[1];
        out->uv[2] = out->uv[0] + w;
        out->uv[3] = out->uv[1] + h;
        out->texNo = tex0->texNo;
    } else {
        w = (tex5->uv[2] - tex5->uv[0]) * 0.2f;
        h = tex5->uv[3] - tex5->uv[1];
        out->uv[0] = tex5->uv[0] + w * (no - 5);
        out->uv[1] = tex5->uv[1];
        out->uv[2] = out->uv[0] + w;
        out->uv[3] = out->uv[1] + h;
        out->texNo = tex5->texNo;
    }
}

u32 getCharX(u32 x)
{
    return x * 8;
}

u32 getCharY(u32 y)
{
    return y * 8;
}

u32 getCharY2(u32 y)
{
    return y * 9;
}
