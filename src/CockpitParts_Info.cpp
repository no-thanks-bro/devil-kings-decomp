/* The bars of the display: health and gauge of the player, health of the enemies. */
#include "CockpitParts_Info.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4GT.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "libc.h"
#include "libgs.h"
#include "main.h"

/* A sine wave between 0 and 1. */
static inline f32 getWaveRate(f32 angle)
{
    return sinf(angle) * 0.5f + 0.5f;
}

cCockpit_PlayerInfo::cCockpit_PlayerInfo()
{
    stockPoly = NULL;
    lifeBarLPoly = NULL;
    lifeBarRPoly = NULL;
    lifeBarC1Poly = NULL;
    lifeBarC2Poly = NULL;
    skillBarLPoly = NULL;
    skillBarRPoly = NULL;
    skillBarC1Poly = NULL;
    skillBarC2Poly = NULL;
    lifeFrameLPoly = NULL;
    lifeFrameRPoly = NULL;
    lifeFrameCPoly = NULL;
    skillFrameLPoly = NULL;
    skillFrameRPoly = NULL;
    skillFrameCPoly = NULL;
    lifeFlashLPoly = NULL;
    lifeFlashRPoly = NULL;
    lifeFlashCPoly = NULL;
    skillFlashLPoly = NULL;
    skillFlashRPoly = NULL;
    skillFlashCPoly = NULL;
    skillSliderPoly = NULL;
    hiddenPoly = NULL;
    lifeImpactLPoly = NULL;
    lifeImpactCPoly = NULL;
    lifeImpactRPoly = NULL;
    skillImpactLPoly = NULL;
    skillImpactCPoly = NULL;
    skillImpactRPoly = NULL;
    stockBarLPoly = NULL;
    stockBarRPoly = NULL;
    stockBarCPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&data, 0, getWorkSize());
}

cCockpit_PlayerInfo::~cCockpit_PlayerInfo()
{
    release();
}

/* Sets position, width and texture of the four parts of a bar that shows value out of max. The ends keep their width; the one in which the
   bar ends is cut off together with its texture. The two middle parts share the rest. */
void SetBar(PolyData *left, PolyData *center1, PolyData *center2, PolyData *right, Work_GradationBar *work, f32 value, f32 max)
{
    f32 width = value * work->scale;
    f32 centerWidth = max * work->scale - (work->widthL + work->widthR);
    f32 edgeL = work->widthL;
    f32 edgeR = edgeL + centerWidth;

    if (IsArea(width, edgeR, edgeR + work->widthR)) {
        f32 half = centerWidth * 0.5f;

        left->xywh[2] = work->widthL;
        left->g.tex = work->texL;
        f32 center1X = left->xywh[0] + left->xywh[2];
        center1->xywh[0] = center1X;
        center1->xywh[1] = left->xywh[1];
        center1->xywh[2] = half;
        center1->xywh[3] = left->xywh[3];
        f32 center2X = center1X + half;
        center2->xywh[0] = center2X;
        center2->xywh[1] = left->xywh[1];
        center2->xywh[2] = half;
        center2->xywh[3] = left->xywh[3];
        f32 rightX = center2X + half;
        right->xywh[0] = rightX;
        right->xywh[1] = left->xywh[1];
        right->xywh[2] = width - (left->xywh[2] + center1->xywh[2] + center2->xywh[2]);
        right->xywh[3] = left->xywh[3];
        TEX *tex = &right->g.tex;
        *tex = work->texR;
        tex->uv[2] = tex->uv[0] + (tex->uv[2] - tex->uv[0]) * (right->xywh[2] / work->widthR);
    } else if (IsArea(width, edgeL, edgeR)) {
        left->xywh[2] = work->widthL;
        left->g.tex = work->texL;
        f32 x = left->xywh[0] + left->xywh[2];
        center1->xywh[0] = x;
        center1->xywh[1] = left->xywh[1];
        center1->xywh[2] = (width - left->xywh[2]) * 0.5f;
        center1->xywh[3] = left->xywh[3];
        x += center1->xywh[2];
        center2->xywh[0] = x;
        center2->xywh[1] = left->xywh[1];
        center2->xywh[2] = (width - left->xywh[2]) * 0.5f;
        center2->xywh[3] = left->xywh[3];
        x += center2->xywh[2];
        right->xywh[0] = x;
        right->xywh[1] = left->xywh[1];
        right->xywh[2] = 0.0f;
        right->xywh[3] = left->xywh[3];
        right->g.tex = work->texR;
    } else if (IsArea(width, 0.0f, edgeL)) {
        f32 rest = 0.0f;

        left->xywh[2] = width;
        left->g.tex = work->texL;
        left->g.tex.uv[2] = left->g.tex.uv[2] * (width / work->widthL);
        f32 center1X = left->xywh[0] + left->xywh[2];
        center1->xywh[0] = center1X;
        center1->xywh[1] = left->xywh[1];
        center1->xywh[2] = rest;
        center1->xywh[3] = left->xywh[3];
        f32 center2X = center1X + rest;
        center2->xywh[0] = center2X;
        center2->xywh[1] = left->xywh[1];
        center2->xywh[2] = rest;
        center2->xywh[3] = left->xywh[3];
        f32 rightX = center2X + rest;
        right->xywh[0] = rightX;
        right->xywh[1] = left->xywh[1];
        right->xywh[2] = rest;
        right->xywh[3] = left->xywh[3];
        right->g.tex = work->texR;
    }
}

/* SetBar() for a bar with one part in the middle. */
void SetBar_3parts(PolyData *left, PolyData *center, PolyData *right, Work_GradationBar *work, f32 value, f32 max)
{
    f32 width = value * work->scale;
    f32 centerWidth = max * work->scale - (work->widthL + work->widthR);
    f32 edgeL = work->widthL;
    f32 edgeR = edgeL + centerWidth;

    if (IsArea(width, edgeR, edgeR + work->widthR)) {
        left->xywh[2] = work->widthL;
        left->g.tex = work->texL;
        f32 centerX = left->xywh[0] + left->xywh[2];
        center->xywh[0] = centerX;
        center->xywh[1] = left->xywh[1];
        center->xywh[2] = centerWidth;
        center->xywh[3] = left->xywh[3];
        f32 rightX = centerX + centerWidth;
        right->xywh[0] = rightX;
        right->xywh[1] = left->xywh[1];
        right->xywh[2] = width - (left->xywh[2] + center->xywh[2]);
        right->xywh[3] = left->xywh[3];
        TEX *tex = &right->g.tex;
        *tex = work->texR;
        tex->uv[2] = tex->uv[0] + (tex->uv[2] - tex->uv[0]) * (right->xywh[2] / work->widthR);
    } else if (IsArea(width, edgeL, edgeR)) {
        left->xywh[2] = work->widthL;
        left->g.tex = work->texL;
        f32 x = left->xywh[0] + left->xywh[2];
        center->xywh[0] = x;
        center->xywh[1] = left->xywh[1];
        center->xywh[2] = width - left->xywh[2];
        center->xywh[3] = left->xywh[3];
        x += center->xywh[2];
        right->xywh[0] = x;
        right->xywh[1] = left->xywh[1];
        right->xywh[2] = 0.0f;
        right->xywh[3] = left->xywh[3];
        right->g.tex = work->texR;
    } else if (IsArea(width, 0.0f, edgeL)) {
        f32 rest = 0.0f;

        left->xywh[2] = width;
        left->g.tex = work->texL;
        left->g.tex.uv[2] = left->g.tex.uv[2] * (width / work->widthL);
        f32 centerX = left->xywh[0] + left->xywh[2];
        center->xywh[0] = centerX;
        center->xywh[1] = left->xywh[1];
        center->xywh[2] = rest;
        center->xywh[3] = left->xywh[3];
        f32 rightX = centerX + rest;
        right->xywh[0] = rightX;
        right->xywh[1] = left->xywh[1];
        right->xywh[2] = rest;
        right->xywh[3] = left->xywh[3];
        right->g.tex = work->texR;
    }
}

void SetFrame(PolyData *left, PolyData *center, PolyData *right, f32 width)
{
    f32 x = left->xywh[0] + left->xywh[2];
    f32 centerWidth = width - (left->xywh[2] + right->xywh[2]);

    center->xywh[0] = x;
    center->xywh[1] = left->xywh[1];
    center->xywh[2] = centerWidth;
    center->xywh[3] = left->xywh[3];
    x += centerWidth;
    right->xywh[0] = x;
    right->xywh[1] = left->xywh[1];
    right->xywh[3] = left->xywh[3];
}

void cCockpit_PlayerInfo::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_LIFE_FRAME_BG]);
    initPolyFT(&poly[POLY_SKILL_FRAME_BG]);
    initPolyFT(&poly[POLY_STOCK]);
    initPolyGT(&poly[POLY_LIFE_BAR_L]);
    initPolyGT(&poly[POLY_LIFE_BAR_R]);
    initPolyGT(&poly[POLY_LIFE_BAR_C1]);
    initPolyGT(&poly[POLY_LIFE_BAR_C2]);
    initPolyGT(&poly[POLY_SKILL_BAR_L]);
    initPolyGT(&poly[POLY_SKILL_BAR_R]);
    initPolyGT(&poly[POLY_SKILL_BAR_C1]);
    initPolyGT(&poly[POLY_SKILL_BAR_C2]);
    initPolyFT(&poly[POLY_LIFE_FRAME_L]);
    initPolyFT(&poly[POLY_LIFE_FRAME_R]);
    initPolyFT(&poly[POLY_LIFE_FRAME_C]);
    initPolyFT(&poly[POLY_SKILL_FRAME_L]);
    initPolyFT(&poly[POLY_SKILL_FRAME_R]);
    initPolyFT(&poly[POLY_SKILL_FRAME_C]);
    initPolyFT(&poly[POLY_LIFE_FRAME_BG_L]);
    initPolyFT(&poly[POLY_LIFE_FRAME_BG]);
    initPolyFT(&poly[POLY_LIFE_FRAME_BG_R]);
    initPolyFT(&poly[POLY_LIFE_FRAME_BG_C]);
    initPolyFT(&poly[POLY_SKILL_FRAME_BG_L]);
    initPolyFT(&poly[POLY_SKILL_FRAME_BG]);
    initPolyFT(&poly[POLY_SKILL_FRAME_BG_R]);
    initPolyFT(&poly[POLY_SKILL_FRAME_BG_C]);
    initPolyFT(&poly[POLY_LIFE_FLASH_L]);
    initPolyFT(&poly[POLY_LIFE_FLASH_R]);
    initPolyFT(&poly[POLY_LIFE_FLASH_C]);
    initPolyFT(&poly[POLY_SKILL_FLASH_L]);
    initPolyFT(&poly[POLY_SKILL_FLASH_R]);
    initPolyFT(&poly[POLY_SKILL_FLASH_C]);
    initPolyGT(&poly[POLY_SKILL_SLIDER]);
    initPolyFT(&poly[POLY_HIDDEN]);
    initPolyFT(&poly[POLY_LIFE_IMPACT_L]);
    initPolyFT(&poly[POLY_LIFE_IMPACT_C]);
    initPolyFT(&poly[POLY_LIFE_IMPACT_R]);
    initPolyFT(&poly[POLY_SKILL_IMPACT_L]);
    initPolyFT(&poly[POLY_SKILL_IMPACT_C]);
    initPolyFT(&poly[POLY_SKILL_IMPACT_R]);
    initPolyFT(&poly[POLY_STOCK_BAR_L]);
    initPolyFT(&poly[POLY_STOCK_BAR_C]);
    initPolyFT(&poly[POLY_STOCK_BAR_R]);
}

void cCockpit_PlayerInfo::setUpdateFlag()
{
    update();
    stockPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    lifeBarLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeBarRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeBarC1Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeBarC2Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillBarLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillBarRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillBarC1Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillBarC2Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeFlashLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeFlashRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeFlashCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillFlashLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillFlashRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillFlashCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    skillSliderPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    lifeImpactLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    lifeImpactCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    lifeImpactRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    skillImpactLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    skillImpactCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    skillImpactRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    lifeFrameLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    lifeFrameRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    lifeFrameCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    skillFrameLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    skillFrameRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    skillFrameCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    stockBarLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    stockBarRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    stockBarCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
}

/* Requests all images from the draw manager and attaches them to the base. */
void cCockpit_PlayerInfo::init()
{
    commonInit();
    release();
    stockPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeBarLPoly = grIdDrawManager->ReqIdPoly4GT();
    lifeBarRPoly = grIdDrawManager->ReqIdPoly4GT();
    lifeBarC1Poly = grIdDrawManager->ReqIdPoly4GT();
    lifeBarC2Poly = grIdDrawManager->ReqIdPoly4GT();
    skillBarLPoly = grIdDrawManager->ReqIdPoly4GT();
    skillBarRPoly = grIdDrawManager->ReqIdPoly4GT();
    skillBarC1Poly = grIdDrawManager->ReqIdPoly4GT();
    skillBarC2Poly = grIdDrawManager->ReqIdPoly4GT();
    lifeFrameLPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeFrameRPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeFrameCPoly = grIdDrawManager->ReqIdPoly4FT();
    skillFrameLPoly = grIdDrawManager->ReqIdPoly4FT();
    skillFrameRPoly = grIdDrawManager->ReqIdPoly4FT();
    skillFrameCPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeFlashLPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeFlashRPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeFlashCPoly = grIdDrawManager->ReqIdPoly4FT();
    skillFlashLPoly = grIdDrawManager->ReqIdPoly4FT();
    skillFlashRPoly = grIdDrawManager->ReqIdPoly4FT();
    skillFlashCPoly = grIdDrawManager->ReqIdPoly4FT();
    skillSliderPoly = grIdDrawManager->ReqIdPoly4GT();
    hiddenPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeImpactLPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeImpactCPoly = grIdDrawManager->ReqIdPoly4FT();
    lifeImpactRPoly = grIdDrawManager->ReqIdPoly4FT();
    skillImpactLPoly = grIdDrawManager->ReqIdPoly4FT();
    skillImpactCPoly = grIdDrawManager->ReqIdPoly4FT();
    skillImpactRPoly = grIdDrawManager->ReqIdPoly4FT();
    stockBarLPoly = grIdDrawManager->ReqIdPoly4FT();
    stockBarRPoly = grIdDrawManager->ReqIdPoly4FT();
    stockBarCPoly = grIdDrawManager->ReqIdPoly4FT();
    stockPoly->SetTexManager(pCockpit->getTexManager());
    lifeBarLPoly->SetTexManager(pCockpit->getTexManager());
    lifeBarRPoly->SetTexManager(pCockpit->getTexManager());
    lifeBarC1Poly->SetTexManager(pCockpit->getTexManager());
    lifeBarC2Poly->SetTexManager(pCockpit->getTexManager());
    skillBarLPoly->SetTexManager(pCockpit->getTexManager());
    skillBarRPoly->SetTexManager(pCockpit->getTexManager());
    skillBarC1Poly->SetTexManager(pCockpit->getTexManager());
    skillBarC2Poly->SetTexManager(pCockpit->getTexManager());
    lifeFrameLPoly->SetTexManager(pCockpit->getTexManager());
    lifeFrameRPoly->SetTexManager(pCockpit->getTexManager());
    lifeFrameCPoly->SetTexManager(pCockpit->getTexManager());
    skillFrameLPoly->SetTexManager(pCockpit->getTexManager());
    skillFrameRPoly->SetTexManager(pCockpit->getTexManager());
    skillFrameCPoly->SetTexManager(pCockpit->getTexManager());
    lifeFlashLPoly->SetTexManager(pCockpit->getTexManager());
    lifeFlashRPoly->SetTexManager(pCockpit->getTexManager());
    lifeFlashCPoly->SetTexManager(pCockpit->getTexManager());
    skillFlashLPoly->SetTexManager(pCockpit->getTexManager());
    skillFlashRPoly->SetTexManager(pCockpit->getTexManager());
    skillFlashCPoly->SetTexManager(pCockpit->getTexManager());
    skillSliderPoly->SetTexManager(pCockpit->getTexManager());
    hiddenPoly->SetTexManager(pCockpit->getTexManager());
    lifeImpactLPoly->SetTexManager(pCockpit->getTexManager());
    lifeImpactCPoly->SetTexManager(pCockpit->getTexManager());
    lifeImpactRPoly->SetTexManager(pCockpit->getTexManager());
    skillImpactLPoly->SetTexManager(pCockpit->getTexManager());
    skillImpactCPoly->SetTexManager(pCockpit->getTexManager());
    skillImpactRPoly->SetTexManager(pCockpit->getTexManager());
    stockBarLPoly->SetTexManager(pCockpit->getTexManager());
    stockBarRPoly->SetTexManager(pCockpit->getTexManager());
    stockBarCPoly->SetTexManager(pCockpit->getTexManager());
    stockPoly->setParent(&base);
    lifeBarLPoly->setParent(&base);
    lifeBarRPoly->setParent(&base);
    lifeBarC1Poly->setParent(&base);
    lifeBarC2Poly->setParent(&base);
    skillBarLPoly->setParent(&base);
    skillBarRPoly->setParent(&base);
    skillBarC1Poly->setParent(&base);
    skillBarC2Poly->setParent(&base);
    lifeFrameLPoly->setParent(&base);
    lifeFrameRPoly->setParent(&base);
    lifeFrameCPoly->setParent(&base);
    skillFrameLPoly->setParent(&base);
    skillFrameRPoly->setParent(&base);
    skillFrameCPoly->setParent(&base);
    lifeFlashLPoly->setParent(&base);
    lifeFlashRPoly->setParent(&base);
    lifeFlashCPoly->setParent(&base);
    skillFlashLPoly->setParent(&base);
    skillFlashRPoly->setParent(&base);
    skillFlashCPoly->setParent(&base);
    skillSliderPoly->setParent(&base);
    hiddenPoly->setParent(&base);
    lifeImpactLPoly->setParent(&base);
    lifeImpactCPoly->setParent(&base);
    lifeImpactRPoly->setParent(&base);
    skillImpactLPoly->setParent(&base);
    skillImpactCPoly->setParent(&base);
    skillImpactRPoly->setParent(&base);
    stockBarLPoly->setParent(&base);
    stockBarRPoly->setParent(&base);
    stockBarCPoly->setParent(&base);
    update_LifeBar();
    update_SkillBar();
    update_SkillStockBar();
    move_SkillStork(true);
    update();
    setUpdateFlag();
    show();
    setAction(ACTION_START);
}

void cCockpit_PlayerInfo::release()
{
    if (stockPoly)
        grIdDrawManager->ReturnIdObject(stockPoly);
    if (lifeBarLPoly)
        grIdDrawManager->ReturnIdObject(lifeBarLPoly);
    if (lifeBarRPoly)
        grIdDrawManager->ReturnIdObject(lifeBarRPoly);
    if (lifeBarC1Poly)
        grIdDrawManager->ReturnIdObject(lifeBarC1Poly);
    if (lifeBarC2Poly)
        grIdDrawManager->ReturnIdObject(lifeBarC2Poly);
    if (skillBarLPoly)
        grIdDrawManager->ReturnIdObject(skillBarLPoly);
    if (skillBarRPoly)
        grIdDrawManager->ReturnIdObject(skillBarRPoly);
    if (skillBarC1Poly)
        grIdDrawManager->ReturnIdObject(skillBarC1Poly);
    if (skillBarC2Poly)
        grIdDrawManager->ReturnIdObject(skillBarC2Poly);
    if (lifeFrameLPoly)
        grIdDrawManager->ReturnIdObject(lifeFrameLPoly);
    if (lifeFrameRPoly)
        grIdDrawManager->ReturnIdObject(lifeFrameRPoly);
    if (lifeFrameCPoly)
        grIdDrawManager->ReturnIdObject(lifeFrameCPoly);
    if (skillFrameLPoly)
        grIdDrawManager->ReturnIdObject(skillFrameLPoly);
    if (skillFrameRPoly)
        grIdDrawManager->ReturnIdObject(skillFrameRPoly);
    if (skillFrameCPoly)
        grIdDrawManager->ReturnIdObject(skillFrameCPoly);
    if (lifeFlashLPoly)
        grIdDrawManager->ReturnIdObject(lifeFlashLPoly);
    if (lifeFlashRPoly)
        grIdDrawManager->ReturnIdObject(lifeFlashRPoly);
    if (lifeFlashCPoly)
        grIdDrawManager->ReturnIdObject(lifeFlashCPoly);
    if (skillFlashLPoly)
        grIdDrawManager->ReturnIdObject(skillFlashLPoly);
    if (skillFlashRPoly)
        grIdDrawManager->ReturnIdObject(skillFlashRPoly);
    if (skillFlashCPoly)
        grIdDrawManager->ReturnIdObject(skillFlashCPoly);
    if (skillSliderPoly)
        grIdDrawManager->ReturnIdObject(skillSliderPoly);
    if (hiddenPoly)
        grIdDrawManager->ReturnIdObject(hiddenPoly);
    if (lifeImpactLPoly)
        grIdDrawManager->ReturnIdObject(lifeImpactLPoly);
    if (lifeImpactCPoly)
        grIdDrawManager->ReturnIdObject(lifeImpactCPoly);
    if (lifeImpactRPoly)
        grIdDrawManager->ReturnIdObject(lifeImpactRPoly);
    if (skillImpactLPoly)
        grIdDrawManager->ReturnIdObject(skillImpactLPoly);
    if (skillImpactCPoly)
        grIdDrawManager->ReturnIdObject(skillImpactCPoly);
    if (skillImpactRPoly)
        grIdDrawManager->ReturnIdObject(skillImpactRPoly);
    if (stockBarLPoly)
        grIdDrawManager->ReturnIdObject(stockBarLPoly);
    if (stockBarCPoly)
        grIdDrawManager->ReturnIdObject(stockBarCPoly);
    if (stockBarRPoly)
        grIdDrawManager->ReturnIdObject(stockBarRPoly);
    stockPoly = NULL;
    lifeBarLPoly = NULL;
    lifeBarRPoly = NULL;
    lifeBarC1Poly = NULL;
    lifeBarC2Poly = NULL;
    skillBarLPoly = NULL;
    skillBarRPoly = NULL;
    skillBarC1Poly = NULL;
    skillBarC2Poly = NULL;
    lifeFrameLPoly = NULL;
    lifeFrameRPoly = NULL;
    lifeFrameCPoly = NULL;
    skillFrameLPoly = NULL;
    skillFrameRPoly = NULL;
    skillFrameCPoly = NULL;
    lifeFlashLPoly = NULL;
    lifeFlashRPoly = NULL;
    lifeFlashCPoly = NULL;
    skillFlashLPoly = NULL;
    skillFlashRPoly = NULL;
    skillFlashCPoly = NULL;
    skillSliderPoly = NULL;
    hiddenPoly = NULL;
    lifeImpactLPoly = NULL;
    lifeImpactCPoly = NULL;
    lifeImpactRPoly = NULL;
    skillImpactLPoly = NULL;
    skillImpactCPoly = NULL;
    skillImpactRPoly = NULL;
    stockBarLPoly = NULL;
    stockBarRPoly = NULL;
    stockBarCPoly = NULL;
    field_0x114 = 0;
}

void SetPolyGradationGT(PolyData *poly, f32 *left, f32 *right)
{
    copyVec(poly->rgba, left);
    copyVec(poly->g.rgba3, left);
    copyVec(poly->g.rgba2, right);
    copyVec(poly->g.rgba1, right);
}

/* Length and colour of the health bar. Its colour is a wave that moves through all four parts: each part gets the colours of the wave at
   its two ends. When the health is almost gone the whole bar blinks in moribundColor instead. */
void cCockpit_PlayerInfo::update_LifeBar()
{
    lifeBarLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);
    lifeBarRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);
    lifeBarC1Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);
    lifeBarC2Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);

    Work_GradationBar *work = &data.lifeBar;
    PolyData *left = &poly[POLY_LIFE_BAR_L];
    PolyData *right = &poly[POLY_LIFE_BAR_R];
    PolyData *center1 = &poly[POLY_LIFE_BAR_C1];
    PolyData *center2 = &poly[POLY_LIFE_BAR_C2];

    f32 angle = PI / (pPl->getInitHp() * work->scale * work->wave); /* of the wave, per pixel */
    static f32 phase = work->phase;

    if (pPl->getHp() > 0) {
        SetBar(left, center1, center2, right, work, pPl->getHp(), pPl->getInitHp());
    } else {
        left->xywh[2] = 0.0f;
        right->xywh[2] = 0.0f;
        center1->xywh[2] = 0.0f;
        center2->xywh[2] = 0.0f;
    }

    if (!PlCtrl.ck_PlMoribund()) {
        VEC colorL;
        VEC colorR;

        {
            f32 begin = 0.0f;
            f32 end = left->xywh[2] * angle;
            f32 rateL = getWaveRate(phase + begin);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(left, colorL, colorR);
        }
        {
            f32 begin = center1->xywh[0] - left->xywh[0];
            f32 end = begin + center1->xywh[2];
            begin *= angle;
            end *= angle;
            f32 rateL = getWaveRate(begin + phase);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(center1, colorL, colorR);
        }
        {
            f32 begin = center2->xywh[0] - left->xywh[0];
            f32 end = begin + center2->xywh[2];
            begin *= angle;
            end *= angle;
            f32 rateL = getWaveRate(begin + phase);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(center2, colorL, colorR);
        }
        {
            f32 begin = right->xywh[0] - left->xywh[0];
            f32 end = begin + right->xywh[2];
            begin *= angle;
            end *= angle;
            f32 rateL = getWaveRate(begin + phase);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(right, colorL, colorR);
        }
    } else {
        ActionPeace act;

        switch (moribundAction.getAction()) {
        case ACTION_STOP:
        case ACTION_END:
            moribundAction.setAction(ACTION_START);
            break;
        }
        SetAction_Reverse(&moribundAction, &act, &data.moribundColor, true, false);
        SetPolyGradationGT(left, act.rgba, act.rgba);
        SetPolyGradationGT(center1, act.rgba, act.rgba);
        SetPolyGradationGT(center2, act.rgba, act.rgba);
        SetPolyGradationGT(right, act.rgba, act.rgba);
    }
    phase += work->speed;
}

void cCockpit_PlayerInfo::move_LifeBar_idle()
{
    lifeBarLPoly->setUpdateFlag(0);
    lifeBarRPoly->setUpdateFlag(0);
    lifeBarC1Poly->setUpdateFlag(0);
    lifeBarC2Poly->setUpdateFlag(0);
    if (!PlCtrl.ck_PlMoribund()) {
        if (pPl->getOldHp() != pPl->getHp())
            update_LifeBar();
    } else {
        update_LifeBar();
    }
}

/* Length and colour of the super combo gauge: a wave as in update_LifeBar(), but it stands still. The full gauge has one colour that
   changes with time. */
void cCockpit_PlayerInfo::update_SkillBar()
{
    static f32 frame = 0.0f;

    skillBarLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);
    skillBarRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);
    skillBarC1Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);
    skillBarC2Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV | cIdObject::UPDATE_RGBA_EX);

    Work_GradationBar *work = &data.skillBar;
    f32 angle = PI / (pPl->get_maxSuperComboGauge() * work->scale * work->wave);
    f32 phase = work->phase;

    PolyData *left = &poly[POLY_SKILL_BAR_L];
    PolyData *right = &poly[POLY_SKILL_BAR_R];
    PolyData *center1 = &poly[POLY_SKILL_BAR_C1];
    PolyData *center2 = &poly[POLY_SKILL_BAR_C2];

    if (pPl->get_superComboGauge() != 0) {
        SetBar(left, center1, center2, right, work, pPl->get_superComboGauge(), pPl->get_maxSuperComboGauge());
    } else {
        left->xywh[2] = 0.0f;
        right->xywh[2] = 0.0f;
        center1->xywh[2] = 0.0f;
        center2->xywh[2] = 0.0f;
    }

    if (pPl->get_superComboGauge() >= pPl->get_maxSuperComboGauge())
        phase += frame;
    if (pPl->get_superComboGauge() < pPl->get_maxSuperComboGauge()) {
        VEC colorL;
        VEC colorR;

        {
            f32 begin = 0.0f;
            f32 end = left->xywh[2] * angle;
            f32 rateL = getWaveRate(phase + begin);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(left, colorL, colorR);
        }
        {
            f32 begin = center1->xywh[0] - left->xywh[0];
            f32 end = begin + center1->xywh[2];
            begin *= angle;
            end *= angle;
            f32 rateL = getWaveRate(begin + phase);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(center1, colorL, colorR);
        }
        {
            f32 begin = center2->xywh[0] - left->xywh[0];
            f32 end = begin + center2->xywh[2];
            begin *= angle;
            end *= angle;
            f32 rateL = getWaveRate(begin + phase);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(center2, colorL, colorR);
        }
        {
            f32 begin = right->xywh[0] - left->xywh[0];
            f32 end = begin + right->xywh[2];
            begin *= angle;
            end *= angle;
            f32 rateL = getWaveRate(begin + phase);
            f32 rateR = getWaveRate(end + phase);
            VectorBlend(colorL, work->colorA, work->colorB, rateL);
            VectorBlend(colorR, work->colorA, work->colorB, rateR);
            SetPolyGradationGT(right, colorL, colorR);
        }
    } else {
        VEC color;
        f32 rate = getWaveRate(phase);

        VectorBlend(color, work->colorA, work->colorB, rate);
        SetPolyGradationGT(left, color, color);
        SetPolyGradationGT(center1, color, color);
        SetPolyGradationGT(center2, color, color);
        SetPolyGradationGT(right, color, color);
    }
    frame += work->speed;
}

void cCockpit_PlayerInfo::update_SkillStockBar()
{
    PolyData *left = &poly[POLY_STOCK_BAR_L];
    PolyData *center = &poly[POLY_STOCK_BAR_C];
    PolyData *right = &poly[POLY_STOCK_BAR_R];

    left->xywh[0] = poly[POLY_SKILL_BAR_L].xywh[0];
    left->xywh[1] = poly[POLY_SKILL_BAR_L].xywh[1];
    left->ft = data.skillBar.texL;
    center->ft = data.skillBar.texC;
    right->ft = data.skillBar.texR;
    copyVec(center->rgba, left->rgba);
    copyVec(right->rgba, left->rgba);
    SetFrame(left, center, right, pPl->get_maxSuperComboGauge() * data.skillBar.scale);
    stockBarLPoly->DrawOn();
    stockBarRPoly->DrawOn();
    stockBarCPoly->DrawOn();
}

void cCockpit_PlayerInfo::move_SkillBar_idle()
{
    skillBarLPoly->setUpdateFlag(0);
    skillBarRPoly->setUpdateFlag(0);
    skillBarC1Poly->setUpdateFlag(0);
    skillBarC2Poly->setUpdateFlag(0);
    if (pPl->get_superComboGauge() < pPl->get_maxSuperComboGauge()) {
        if (pPl->get_superComboGauge() != pPl->get_oldSuperComboGauge())
            update_SkillBar();
    } else {
        update_SkillBar();
    }

    bool isFirstStock = pPl->get_superComboGaugeStock() != 0 && pPl->get_preSuperComboGaugeStock() == 0;
    if (isFirstStock) {
        update_SkillStockBar();
        stockBarLPoly->DrawOn();
        stockBarRPoly->DrawOn();
        stockBarCPoly->DrawOn();
    }
    if (pPl->get_superComboGaugeStock() == 0) {
        stockBarLPoly->DrawOff();
        stockBarRPoly->DrawOff();
        stockBarCPoly->DrawOff();
    }
}

void cCockpit_PlayerInfo::move_SkillStork(bool isInit)
{
    static f32 offsetX = 8.0f;
    static f32 offsetY = 0.0f;

    if (pPl->get_superComboGaugeStock() == 0)
        stockPoly->DrawOff();
    else
        stockPoly->DrawOn();
    if (pPl->get_superComboGaugeStock() != pPl->get_preSuperComboGaugeStock() || isInit == true) {
        poly[POLY_STOCK].xywh[0] = pPl->get_maxSuperComboGauge() * data.skillBar.scale + data.skillFrameAdd + poly[POLY_SKILL_FRAME_L].xywh[0] + offsetX;
        poly[POLY_STOCK].xywh[1] = poly[POLY_SKILL_FRAME_L].xywh[1] + poly[POLY_SKILL_FRAME_L].xywh[3] * 0.5f + offsetY;
    }
    poly[POLY_STOCK].ft = data.stockTex.tex[pPl->get_superComboGaugeStock()];
}

void cCockpit_PlayerInfo::set_LifeFrame()
{
    SetFrame(&poly[POLY_LIFE_FRAME_L], &poly[POLY_LIFE_FRAME_C], &poly[POLY_LIFE_FRAME_R], pPl->getInitHp() * data.lifeBar.scale + data.lifeFrameAdd);
}

void cCockpit_PlayerInfo::set_LifeFrameBG()
{
}

/* A bright copy of the health bar that changes its size and colour for work->time frames. idle() starts it when the health is full again. */
void cCockpit_PlayerInfo::move_LifeBar_Flash()
{
    Work_BarFlash *work = &data.lifeFlashWork;
    cActionCtrl *ctrl = &lifeFlash.action;
    PolyData *left = &poly[POLY_LIFE_FLASH_L];
    PolyData *right = &poly[POLY_LIFE_FLASH_R];
    PolyData *center = &poly[POLY_LIFE_FLASH_C];
    cIdPoly4FT *leftPoly = lifeFlashLPoly;
    cIdPoly4FT *rightPoly = lifeFlashRPoly;
    cIdPoly4FT *centerPoly = lifeFlashCPoly;
    f32 width = pPl->getInitHp() * data.lifeBar.scale;

    switch (ctrl->getAction()) {
    case ACTION_START:
        copyVec(left->xywh, poly[POLY_LIFE_BAR_L].xywh);
        copyVec(lifeFlash.rgba, work->colorStart);
        copyVec(left->rgba, lifeFlash.rgba);
        copyVec(right->rgba, lifeFlash.rgba);
        copyVec(center->rgba, lifeFlash.rgba);
        ctrl->setAction(ACTION_MOVE);
        break;
    case ACTION_MOVE:
        if (ctrl->getFrame() == 0.0f) {
            leftPoly->DrawOn();
            rightPoly->DrawOn();
            centerPoly->DrawOn();
        }
        if (ctrl->getFrame() > work->time) {
            leftPoly->DrawOff();
            rightPoly->DrawOff();
            centerPoly->DrawOff();
            ctrl->setAction(ACTION_STOP);
        } else {
            f32 rate = ctrl->getFrame() / work->time;
            f32 addW = FloatBlend(work->addWEnd, work->addWStart, rate);
            f32 height = FloatBlend(work->heightEnd, work->heightStart, rate);
            width += addW;
            left->xywh[3] = height;
            left->xywh[0] = poly[POLY_LIFE_BAR_L].xywh[0] - addW * 0.5f;
            VectorBlend(lifeFlash.rgba, work->colorEnd, work->colorStart, rate);
            copyVec(left->rgba, lifeFlash.rgba);
            copyVec(right->rgba, lifeFlash.rgba);
            copyVec(center->rgba, lifeFlash.rgba);
            ctrl->addFrame();
        }
        break;
    case ACTION_STOP:
        leftPoly->DrawOff();
        rightPoly->DrawOff();
        centerPoly->DrawOff();
        ctrl->setAction(ACTION_END);
        break;
    case ACTION_END:
        leftPoly->DrawOff();
        rightPoly->DrawOff();
        centerPoly->DrawOff();
        ctrl->getFrame();
        break;
    }
    SetFrame(left, center, right, width);
}

void cCockpit_PlayerInfo::move_LifeBar_Impact()
{
    cActionCtrl *ctrl = &lifeImpact.action;
    PolyData *left = &poly[POLY_LIFE_IMPACT_L];
    PolyData *right = &poly[POLY_LIFE_IMPACT_R];
    Work_GradationBar *work = &data.lifeBar;
    PolyData *center = &poly[POLY_LIFE_IMPACT_C];
    cIdPoly4FT *leftPoly = lifeImpactLPoly;
    cIdPoly4FT *rightPoly = lifeImpactRPoly;
    cIdPoly4FT *centerPoly = lifeImpactCPoly;

    switch (ctrl->getAction()) {
    case ACTION_START:
        copyVec(left->xywh, poly[POLY_LIFE_BAR_L].xywh);
        copyVec(center->xywh, poly[POLY_LIFE_BAR_C1].xywh);
        copyVec(right->xywh, poly[POLY_LIFE_BAR_R].xywh);
        lifeImpact.start = pPl->getOldHp();
        lifeImpact.end = pPl->getHp();
        lifeImpact.now = lifeImpact.start;
        leftPoly->DrawOn();
        rightPoly->DrawOn();
        centerPoly->DrawOn();
        ctrl->setAction(ACTION_MOVE);
        break;
    case ACTION_MOVE:
        lifeImpact.now -= data.lifeImpactSpeed;
        if (lifeImpact.now <= lifeImpact.end)
            ctrl->setAction(ACTION_STOP);
        ctrl->getFrame();
        break;
    case ACTION_STOP:
        leftPoly->DrawOff();
        rightPoly->DrawOff();
        centerPoly->DrawOff();
        break;
    }
    SetBar_3parts(left, center, right, work, lifeImpact.now, pPl->getInitHp());
}

void cCockpit_PlayerInfo::move_SkillBar_Impact()
{
    cActionCtrl *ctrl = &skillImpact.action;
    PolyData *left = &poly[POLY_SKILL_IMPACT_L];
    PolyData *right = &poly[POLY_SKILL_IMPACT_R];
    Work_GradationBar *work = &data.skillBar;
    PolyData *center = &poly[POLY_SKILL_IMPACT_C];
    cIdPoly4FT *leftPoly = skillImpactLPoly;
    cIdPoly4FT *rightPoly = skillImpactRPoly;
    cIdPoly4FT *centerPoly = skillImpactCPoly;

    switch (ctrl->getAction()) {
    case ACTION_START:
        copyVec(left->xywh, poly[POLY_SKILL_BAR_L].xywh);
        copyVec(center->xywh, poly[POLY_SKILL_BAR_C1].xywh);
        copyVec(right->xywh, poly[POLY_SKILL_BAR_R].xywh);
        skillImpact.start = pPl->get_oldSuperComboGauge();
        skillImpact.end = pPl->get_superComboGauge();
        skillImpact.now = skillImpact.start;
        leftPoly->DrawOn();
        rightPoly->DrawOn();
        centerPoly->DrawOn();
        ctrl->setAction(ACTION_MOVE);
        break;
    case ACTION_MOVE:
        skillImpact.now -= data.skillImpactSpeed;
        if (skillImpact.now <= skillImpact.end)
            ctrl->setAction(ACTION_STOP);
        ctrl->getFrame();
        break;
    case ACTION_STOP:
        leftPoly->DrawOff();
        rightPoly->DrawOff();
        centerPoly->DrawOff();
        break;
    }
    SetBar_3parts(left, center, right, work, skillImpact.now, pPl->get_maxSuperComboGauge());
}

void cCockpit_PlayerInfo::set_SkillFrame()
{
    Work_GradationBar *work = &data.skillBar;
    f32 width = pPl->get_maxSuperComboGauge() * work->scale + data.skillFrameAdd;

    SetFrame(&poly[POLY_SKILL_FRAME_L], &poly[POLY_SKILL_FRAME_C], &poly[POLY_SKILL_FRAME_R], width);
}

void cCockpit_PlayerInfo::set_SkillFrameBG()
{
}

/* A light that runs over the gauge from left to right, again and again while the gauge is not full. At both ends of the bar it is cut off
   together with its texture: rest is its width inside at the left end, over the width outside at the right end. */
void cCockpit_PlayerInfo::move_SkillSlider_idle()
{
    f32 width = data.skillBar.scale * pPl->get_superComboGauge();
    f32 maxWidth = data.skillBar.scale * pPl->get_maxSuperComboGauge();
    PolyData *slider = &poly[POLY_SKILL_SLIDER];
    PolyData *bar = &poly[POLY_SKILL_BAR_L];

    switch (skillSlider.action.getAction()) {
    case ACTION_START:
        slider->g.tex = data.sliderTex;
        skillSlider.x = bar->xywh[0] - slider->xywh[2];
        skillSliderPoly->DrawOff();
        skillSlider.action.setAction(ACTION_MOVE);
        break;
    case ACTION_MOVE: {
        slider->xywh[0] = skillSlider.x;
        slider->xywh[2] = data.sliderWidth;
        slider->g.tex = data.sliderTex;
        if (skillSlider.action.getFrame() == 0.0f)
            skillSliderPoly->DrawOn();
        if (width < 0.01f)
            skillSliderPoly->DrawOff();
        skillSlider.x += data.sliderSpeed;
        if (skillSlider.x < bar->xywh[0]) {
            f32 rest = skillSlider.x + data.sliderWidth - bar->xywh[0];
            if (rest < 0.0f) {
                skillSliderPoly->DrawOff();
            } else {
                slider->xywh[0] = bar->xywh[0];
                if (rest < width)
                    slider->xywh[2] = rest;
                else
                    slider->xywh[2] = width;
            }
        } else {
            f32 right = bar->xywh[0] + width;
            f32 sliderRight = skillSlider.x + slider->xywh[2];
            if (sliderRight > right) {
                f32 over = sliderRight - right;
                if (over > slider->xywh[2]) {
                    skillSliderPoly->DrawOff();
                } else {
                    slider->xywh[0] = skillSlider.x;
                    slider->xywh[2] = data.sliderWidth - over;
                }
            }
        }
        f32 rate = slider->xywh[2] / data.sliderWidth;
        f32 texRight = data.sliderTex.uv[2];
        f32 texLeft = data.sliderTex.uv[0];
        f32 texWidth = texRight - texLeft;

        if (bar->xywh[0] < slider->xywh[0]) {
            slider->g.tex.uv[0] = texLeft;
            slider->g.tex.uv[2] = texLeft + texWidth * rate;
        } else {
            slider->g.tex.uv[2] = texRight;
            slider->g.tex.uv[0] = texRight - texWidth * rate;
        }
        skillSlider.action.getFrame();
        if (skillSlider.x > bar->xywh[0] + maxWidth)
            skillSlider.action.setAction(ACTION_START);
        break;
    }
    case ACTION_END:
        skillSlider.action.setAction(ACTION_START);
        break;
    }
}

/* move_LifeBar_Flash() for the gauge. idle() starts it again and again while the gauge is full. */
void cCockpit_PlayerInfo::move_SkillBar_Flash()
{
    Work_GradationBar *bar = &data.skillBar;
    Work_BarFlash *work = &data.skillFlashWork;
    f32 width = pPl->get_superComboGauge() * bar->scale;
    cActionCtrl *ctrl = &skillFlash.action;
    PolyData *left = &poly[POLY_SKILL_FLASH_L];
    PolyData *right = &poly[POLY_SKILL_FLASH_R];
    PolyData *center = &poly[POLY_SKILL_FLASH_C];
    cIdPoly4FT *leftPoly = skillFlashLPoly;
    cIdPoly4FT *rightPoly = skillFlashRPoly;
    cIdPoly4FT *centerPoly = skillFlashCPoly;

    switch (ctrl->getAction()) {
    case ACTION_START:
        copyVec(left->xywh, poly[POLY_SKILL_BAR_L].xywh);
        copyVec(skillFlash.rgba, work->colorStart);
        copyVec(left->rgba, skillFlash.rgba);
        copyVec(right->rgba, skillFlash.rgba);
        copyVec(center->rgba, skillFlash.rgba);
        ctrl->setAction(ACTION_MOVE);
        break;
    case ACTION_MOVE:
        if (ctrl->getFrame() == 0.0f) {
            leftPoly->DrawOn();
            rightPoly->DrawOn();
            centerPoly->DrawOn();
        }
        if (ctrl->getFrame() > work->time) {
            leftPoly->DrawOff();
            rightPoly->DrawOff();
            centerPoly->DrawOff();
            ctrl->setAction(ACTION_STOP);
        } else {
            f32 rate = ctrl->getFrame() / work->time;
            f32 addW = FloatBlend(work->addWEnd, work->addWStart, rate);
            f32 height = FloatBlend(work->heightEnd, work->heightStart, rate);
            width += addW;
            left->xywh[3] = height;
            left->xywh[0] = poly[POLY_SKILL_BAR_L].xywh[0] - addW * 0.5f;
            VectorBlend(skillFlash.rgba, work->colorEnd, work->colorStart, rate);
            copyVec(left->rgba, skillFlash.rgba);
            copyVec(right->rgba, skillFlash.rgba);
            copyVec(center->rgba, skillFlash.rgba);
            ctrl->addFrame();
        }
        break;
    case ACTION_STOP:
        leftPoly->DrawOff();
        rightPoly->DrawOff();
        centerPoly->DrawOff();
        ctrl->setAction(ACTION_END);
        break;
    case ACTION_END:
        leftPoly->DrawOff();
        rightPoly->DrawOff();
        centerPoly->DrawOff();
        ctrl->getFrame();
        break;
    }
    SetFrame(left, center, right, width);
}

f32 *rotVector_Z(f32 *out, f32 *v, f32 angle)
{
    MTX m;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, angle);
    sceVu0ApplyMatrix(out, m[0], v);
    return out;
}

void cCockpit_PlayerInfo::move()
{
    set_LifeFrame();
    set_LifeFrameBG();
    set_SkillFrame();
    set_SkillFrameBG();
    switch (getAction()) {
    case ACTION_START:
        poly[POLY_LIFE_BAR_L].g.tex = data.lifeBar.texL;
        poly[POLY_LIFE_BAR_C1].g.tex = data.lifeBar.texC;
        poly[POLY_LIFE_BAR_C2].g.tex = data.lifeBar.texC;
        poly[POLY_LIFE_BAR_R].g.tex = data.lifeBar.texR;
        poly[POLY_SKILL_BAR_L].g.tex = data.skillBar.texL;
        poly[POLY_SKILL_BAR_C1].g.tex = data.skillBar.texC;
        poly[POLY_SKILL_BAR_C2].g.tex = data.skillBar.texC;
        poly[POLY_SKILL_BAR_R].g.tex = data.skillBar.texR;
        poly[POLY_LIFE_IMPACT_L].ft = data.lifeBar.texL;
        poly[POLY_LIFE_IMPACT_C].ft = data.lifeBar.texC;
        poly[POLY_LIFE_IMPACT_R].ft = data.lifeBar.texR;
        poly[POLY_SKILL_IMPACT_L].ft = data.skillBar.texL;
        poly[POLY_SKILL_IMPACT_C].ft = data.skillBar.texC;
        poly[POLY_SKILL_IMPACT_R].ft = data.skillBar.texR;
        setAction(ACTION_END);
        return;
    case ACTION_STOP:
        setAction(ACTION_END);
        break;
    case ACTION_END:
        idle();
        break;
    }
    move_SkillStork(false);
    move_LifeBar_Flash();
    move_LifeBar_Impact();
    move_SkillBar_Impact();
    move_SkillBar_Flash();
    addFrame();
    update();
}

void cCockpit_PlayerInfo::idle()
{
    move_LifeBar_idle();
    move_SkillBar_idle();
    if (pPl->get_superComboGauge() < pPl->get_maxSuperComboGauge())
        move_SkillSlider_idle();
    else
        skillSliderPoly->DrawOff();

    if (pPl->getHp() == pPl->getInitHp() && pPl->getHp() != pPl->getOldHp()) {
        if (lifeFlash.action.getAction() == ACTION_END)
            lifeFlash.action.setAction(ACTION_START);
    }
    if (pPl->get_maxSuperComboGauge() <= pPl->get_superComboGauge()) {
        if (skillFlash.action.getAction() == ACTION_END)
            skillFlash.action.setAction(ACTION_START);
    }

    VEC pos;
    if (pPl->get_superComboGaugeStock() > pPl->get_preSuperComboGaugeStock()) {
        stockPoly->get_XYWH_global(pos, NULL, NULL, NULL, NULL, NULL);
        if (!Flg_ck(Sys.stopFlag, STOP_PLAYER)) {
            pCockpit->playEffectID(EFFECT_STOCK, pos, poly[POLY_SKILL_SLIDER].priority, cCockpit::EFFECT_KIND);
            pCockpit->playSE(cCockpit::SE_STOCK, 0);
        }
    } else if (pPl->get_superComboGaugeStock() < pPl->get_preSuperComboGaugeStock()) {
        stockPoly->get_XYWH_global(pos, NULL, NULL, NULL, NULL, NULL);
    }

    int lifeLimit = pPl->getOldHp() - data.lifeImpactMin;
    int skillLimit = pPl->get_oldSuperComboGauge() - data.skillImpactMin;
    if (pPl->getHp() < lifeLimit)
        lifeImpact.action.setAction(ACTION_START);
    if ((int)pPl->get_superComboGauge() < skillLimit)
        skillImpact.action.setAction(ACTION_START);
}

void cCockpit_PlayerInfo::show()
{
    stockPoly->resume();
    lifeBarLPoly->resume();
    lifeBarRPoly->resume();
    lifeBarC1Poly->resume();
    lifeBarC2Poly->resume();
    skillBarLPoly->resume();
    skillBarRPoly->resume();
    skillBarC1Poly->resume();
    skillBarC2Poly->resume();
    lifeFrameLPoly->resume();
    lifeFrameRPoly->resume();
    lifeFrameCPoly->resume();
    skillFrameLPoly->resume();
    skillFrameRPoly->resume();
    skillFrameCPoly->resume();
    lifeFlashLPoly->resume();
    lifeFlashRPoly->resume();
    lifeFlashCPoly->resume();
    skillFlashLPoly->resume();
    skillFlashRPoly->resume();
    skillFlashCPoly->resume();
    skillSliderPoly->resume();
    hiddenPoly->resume();
    lifeImpactLPoly->resume();
    lifeImpactCPoly->resume();
    lifeImpactRPoly->resume();
    skillImpactLPoly->resume();
    skillImpactCPoly->resume();
    skillImpactRPoly->resume();
    stockBarLPoly->resume();
    stockBarRPoly->resume();
    stockBarCPoly->resume();
}

void cCockpit_PlayerInfo::hide()
{
    stockPoly->hide();
    lifeBarLPoly->hide();
    lifeBarRPoly->hide();
    lifeBarC1Poly->hide();
    lifeBarC2Poly->hide();
    skillBarLPoly->hide();
    skillBarRPoly->hide();
    skillBarC1Poly->hide();
    skillBarC2Poly->hide();
    lifeFrameLPoly->hide();
    lifeFrameRPoly->hide();
    lifeFrameCPoly->hide();
    skillFrameLPoly->hide();
    skillFrameRPoly->hide();
    skillFrameCPoly->hide();
    lifeFlashLPoly->hide();
    lifeFlashRPoly->hide();
    lifeFlashCPoly->hide();
    skillFlashLPoly->hide();
    skillFlashRPoly->hide();
    skillFlashCPoly->hide();
    skillSliderPoly->hide();
    hiddenPoly->hide();
    lifeImpactLPoly->hide();
    lifeImpactCPoly->hide();
    lifeImpactRPoly->hide();
    skillImpactLPoly->hide();
    skillImpactCPoly->hide();
    skillImpactRPoly->hide();
    stockBarLPoly->hide();
    stockBarRPoly->hide();
    stockBarCPoly->hide();
}

void *cCockpit_PlayerInfo::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_PlayerInfo::getWorkDataPtr()
{
    return &data;
}

void cCockpit_PlayerInfo::update()
{
    base.setPoly(&poly[POLY_BASE]);
    stockPoly->setPoly(&poly[POLY_STOCK]);
    lifeBarLPoly->setPoly(&poly[POLY_LIFE_BAR_L]);
    lifeBarRPoly->setPoly(&poly[POLY_LIFE_BAR_R]);
    lifeBarC1Poly->setPoly(&poly[POLY_LIFE_BAR_C1]);
    lifeBarC2Poly->setPoly(&poly[POLY_LIFE_BAR_C2]);
    skillBarLPoly->setPoly(&poly[POLY_SKILL_BAR_L]);
    skillBarRPoly->setPoly(&poly[POLY_SKILL_BAR_R]);
    skillBarC1Poly->setPoly(&poly[POLY_SKILL_BAR_C1]);
    skillBarC2Poly->setPoly(&poly[POLY_SKILL_BAR_C2]);
    lifeFrameLPoly->setPoly(&poly[POLY_LIFE_FRAME_L]);
    lifeFrameRPoly->setPoly(&poly[POLY_LIFE_FRAME_R]);
    lifeFrameCPoly->setPoly(&poly[POLY_LIFE_FRAME_C]);
    skillFrameLPoly->setPoly(&poly[POLY_SKILL_FRAME_L]);
    skillFrameRPoly->setPoly(&poly[POLY_SKILL_FRAME_R]);
    skillFrameCPoly->setPoly(&poly[POLY_SKILL_FRAME_C]);
    lifeFlashLPoly->setPoly(&poly[POLY_LIFE_FLASH_L]);
    lifeFlashRPoly->setPoly(&poly[POLY_LIFE_FLASH_R]);
    lifeFlashCPoly->setPoly(&poly[POLY_LIFE_FLASH_C]);
    skillFlashLPoly->setPoly(&poly[POLY_SKILL_FLASH_L]);
    skillFlashRPoly->setPoly(&poly[POLY_SKILL_FLASH_R]);
    skillFlashCPoly->setPoly(&poly[POLY_SKILL_FLASH_C]);
    skillSliderPoly->setPoly(&poly[POLY_SKILL_SLIDER]);
    hiddenPoly->setPoly(&poly[POLY_HIDDEN]);
    lifeImpactLPoly->setPoly(&poly[POLY_LIFE_IMPACT_L]);
    lifeImpactCPoly->setPoly(&poly[POLY_LIFE_IMPACT_C]);
    lifeImpactRPoly->setPoly(&poly[POLY_LIFE_IMPACT_R]);
    skillImpactLPoly->setPoly(&poly[POLY_SKILL_IMPACT_L]);
    skillImpactCPoly->setPoly(&poly[POLY_SKILL_IMPACT_C]);
    skillImpactRPoly->setPoly(&poly[POLY_SKILL_IMPACT_R]);
    stockBarLPoly->setPoly(&poly[POLY_STOCK_BAR_L]);
    stockBarRPoly->setPoly(&poly[POLY_STOCK_BAR_R]);
    stockBarCPoly->setPoly(&poly[POLY_STOCK_BAR_C]);
    base.update();
    stockPoly->update();
    lifeBarLPoly->update();
    lifeBarRPoly->update();
    lifeBarC1Poly->update();
    lifeBarC2Poly->update();
    skillBarLPoly->update();
    skillBarRPoly->update();
    skillBarC1Poly->update();
    skillBarC2Poly->update();
    lifeFrameLPoly->update();
    lifeFrameRPoly->update();
    lifeFrameCPoly->update();
    skillFrameLPoly->update();
    skillFrameRPoly->update();
    skillFrameCPoly->update();
    lifeFlashLPoly->update();
    lifeFlashRPoly->update();
    lifeFlashCPoly->update();
    skillFlashLPoly->update();
    skillFlashRPoly->update();
    skillFlashCPoly->update();
    skillSliderPoly->update();
    hiddenPoly->update();
    lifeImpactLPoly->update();
    lifeImpactCPoly->update();
    lifeImpactRPoly->update();
    skillImpactLPoly->update();
    skillImpactCPoly->update();
    skillImpactRPoly->update();
    stockBarLPoly->update();
    stockBarRPoly->update();
    stockBarCPoly->update();
}

cCockpit_EnemyInfo::cCockpit_EnemyInfo()
{
    frameLPoly = NULL;
    frameRPoly = NULL;
    frameCPoly = NULL;
    barPoly = NULL;
    namePoly = NULL;
    pEm = NULL;
    gaugeOn = 0;
    memset(poly, 0, sizeof(poly));
    memset(&barScale, 0, getWorkSize());
}

cCockpit_EnemyInfo::~cCockpit_EnemyInfo()
{
    release();
}

void cCockpit_EnemyInfo::init()
{
    commonInit();
    release();
    frameLPoly = grIdDrawManager->ReqIdPoly4FT();
    frameRPoly = grIdDrawManager->ReqIdPoly4FT();
    frameCPoly = grIdDrawManager->ReqIdPoly4FT();
    barPoly = grIdDrawManager->ReqIdPoly4FT();
    namePoly = grIdDrawManager->ReqIdPoly4FT();
    frameLPoly->setParent(&base);
    frameRPoly->setParent(&base);
    frameCPoly->setParent(&base);
    barPoly->setParent(&base);
    namePoly->setParent(&base);
    frameLPoly->SetTexManager(pCockpit->getTexManager());
    frameRPoly->SetTexManager(pCockpit->getTexManager());
    frameCPoly->SetTexManager(pCockpit->getTexManager());
    barPoly->SetTexManager(pCockpit->getTexManager());
    namePoly->SetTexManager(pCockpit->getTexManager());
    hide();
    update();
    setUpdateFlag();
}

void cCockpit_EnemyInfo::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_FRAME_L]);
    initPolyFT(&poly[POLY_FRAME_R]);
    initPolyFT(&poly[POLY_FRAME_C]);
    initPolyFT(&poly[POLY_BAR]);
    initPolyFT(&poly[POLY_FACE]);
    initPolyFT(&poly[POLY_NAME]);
}

void cCockpit_EnemyInfo::setUpdateFlag()
{
    frameLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    frameRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    frameCPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    barPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    namePoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_UV);
}

void cCockpit_EnemyInfo::release()
{
    if (frameLPoly)
        grIdDrawManager->ReturnIdObject(frameLPoly);
    if (frameRPoly)
        grIdDrawManager->ReturnIdObject(frameRPoly);
    if (frameCPoly)
        grIdDrawManager->ReturnIdObject(frameCPoly);
    if (barPoly)
        grIdDrawManager->ReturnIdObject(barPoly);
    if (namePoly)
        grIdDrawManager->ReturnIdObject(namePoly);
    frameLPoly = NULL;
    frameRPoly = NULL;
    frameCPoly = NULL;
    barPoly = NULL;
    namePoly = NULL;
    field_0x114 = 0;
}

/* The scale of an enemy's health bar, by the difficulty: the enemies have more health on some difficulties, but their bars do not get longer. */
static f32 DifficultyScaleTbl[4] = { 1.0f, 0.44974008f, 0.21968617f, 1.0f };
static VEC LifeBarColor = { 192.0f, 16.0f, 16.0f, 128.0f };

void cCockpit_EnemyInfo::move_LifeFrame()
{
    int hp = pEm->getInitHp();
    u8 difficulty = Game.GetRealDifficulty();

    SetFrame(&poly[POLY_FRAME_L], &poly[POLY_FRAME_C], &poly[POLY_FRAME_R], hp * barScale * DifficultyScaleTbl[difficulty] + frameAdd);
}

void cCockpit_EnemyInfo::move_LifeBar()
{
    int hp = pEm->getHp();
    u8 difficulty = Game.GetRealDifficulty();
    PolyData *bar = &poly[POLY_BAR];

    bar->xywh[2] = hp * barScale * DifficultyScaleTbl[difficulty];
    if (pEm->getBasaraUpTime())
        copyVec(bar->rgba, g_vLifeBar_Color_basara);
    else
        copyVec(bar->rgba, LifeBarColor);
}

void cCockpit_EnemyInfo::move_Face_Name()
{
    if (!isATAT) {
        if (pEm->getNameId() >= 0 && pEm->getNameId() < NAME_MAX) {
            poly[POLY_FACE].ft = faceTex[pEm->getNameId()];
            poly[POLY_NAME].ft = nameTex[pEm->getNameId()];
        }
    } else {
        poly[POLY_FACE].ft = faceTex[NAME_ATAT];
        poly[POLY_NAME].ft = nameTex[NAME_ATAT];
    }
}

void cCockpit_EnemyInfo::move()
{
    idle();
    if (gaugeOn == 1) {
        drawOn();
        move_LifeFrame();
        move_LifeBar();
        move_Face_Name();
    } else {
        drawOff();
    }
    addFrame();
    update();
    pEm = NULL;
    gaugeOn = 0;
}

void cCockpit_EnemyInfo::idle()
{
}

void cCockpit_EnemyInfo::show()
{
    frameLPoly->resume();
    frameRPoly->resume();
    frameCPoly->resume();
    barPoly->resume();
    namePoly->resume();
}

void cCockpit_EnemyInfo::hide()
{
    frameLPoly->hide();
    frameRPoly->hide();
    frameCPoly->hide();
    barPoly->hide();
    namePoly->hide();
}

void cCockpit_EnemyInfo::drawOn()
{
    frameLPoly->DrawOn();
    frameRPoly->DrawOn();
    frameCPoly->DrawOn();
    barPoly->DrawOn();
    namePoly->DrawOn();
}

void cCockpit_EnemyInfo::drawOff()
{
    frameLPoly->DrawOff();
    frameRPoly->DrawOff();
    frameCPoly->DrawOff();
    barPoly->DrawOff();
    namePoly->DrawOff();
}

void *cCockpit_EnemyInfo::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_EnemyInfo::getWorkDataPtr()
{
    return &barScale;
}

void cCockpit_EnemyInfo::update()
{
    base.setPoly(&poly[POLY_BASE]);
    frameLPoly->setPoly(&poly[POLY_FRAME_L]);
    frameRPoly->setPoly(&poly[POLY_FRAME_R]);
    frameCPoly->setPoly(&poly[POLY_FRAME_C]);
    barPoly->setPoly(&poly[POLY_BAR]);
    namePoly->setPoly(&poly[POLY_NAME]);
    base.update();
    frameLPoly->update();
    frameRPoly->update();
    frameCPoly->update();
    barPoly->update();
    namePoly->update();
}

cCockpit_MultiGauge::cCockpit_MultiGauge()
{
    frameLPoly = NULL;
    frameRPoly = NULL;
    frameCPoly = NULL;
    barPoly = NULL;
    namePoly = NULL;
    numberPoly = NULL;
    gaugeOn = 0;
    gauge = 0.0f;
    gaugeMax = GAUGE_MAX;
    memset(poly, 0, sizeof(poly));
    memset(&barWidth, 0, getWorkSize());
}

cCockpit_MultiGauge::~cCockpit_MultiGauge()
{
    release();
}

void cCockpit_MultiGauge::init()
{
    commonInit();
    release();
    frameLPoly = grIdDrawManager->ReqIdPoly4FT();
    frameRPoly = grIdDrawManager->ReqIdPoly4FT();
    frameCPoly = grIdDrawManager->ReqIdPoly4FT();
    barPoly = grIdDrawManager->ReqIdPoly4FT();
    namePoly = grIdDrawManager->ReqIdPoly4FT();
    numberPoly = grIdDrawManager->ReqIdPoly4FT();
    frameLPoly->setParent(&base);
    frameRPoly->setParent(&base);
    frameCPoly->setParent(&base);
    barPoly->setParent(&base);
    namePoly->setParent(&base);
    numberPoly->setParent(&base);
    frameLPoly->SetTexManager(pCockpit->getTexManager());
    frameRPoly->SetTexManager(pCockpit->getTexManager());
    frameCPoly->SetTexManager(pCockpit->getTexManager());
    barPoly->SetTexManager(pCockpit->getTexManager());
    namePoly->SetTexManager(pCockpit->getTexManager());
    numberPoly->SetTexManager(pCockpit->getTexManager());

    cTexManager *texManager = pCockpit->getTexManager();
    VRAM_INFO *vramInfo = &Vinfo[texManager->vinfoNo[numberTex.texNo]];
    f32 width = vramInfo->width * (numberTex.uv[2] - numberTex.uv[0]);
    f32 height = vramInfo->height * (numberTex.uv[3] - numberTex.uv[1]);
    number.init(texManager, numberTex.texNo, 2, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    number.drawOff();
    hide();
    update();
    setUpdateFlag();
    gaugeOn = 0;
    gauge = 0.0f;
    gaugeMax = GAUGE_MAX;
    roomNo = Game.get_roomNo();
}

void cCockpit_MultiGauge::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_FRAME_L]);
    initPolyFT(&poly[POLY_FRAME_R]);
    initPolyFT(&poly[POLY_FRAME_C]);
    initPolyFT(&poly[POLY_BAR]);
    initPolyFT(&poly[POLY_NAME]);
    initPolyFT(&poly[POLY_NUMBER]);
}

void cCockpit_MultiGauge::setUpdateFlag()
{
    frameLPoly->setUpdateFlag(0);
    frameRPoly->setUpdateFlag(0);
    frameCPoly->setUpdateFlag(0);
    numberPoly->setUpdateFlag(0);
    barPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    namePoly->setUpdateFlag(cIdObject::UPDATE_UV);
}

void cCockpit_MultiGauge::release()
{
    if (frameLPoly)
        grIdDrawManager->ReturnIdObject(frameLPoly);
    if (frameRPoly)
        grIdDrawManager->ReturnIdObject(frameRPoly);
    if (frameCPoly)
        grIdDrawManager->ReturnIdObject(frameCPoly);
    if (barPoly)
        grIdDrawManager->ReturnIdObject(barPoly);
    if (namePoly)
        grIdDrawManager->ReturnIdObject(namePoly);
    if (numberPoly)
        grIdDrawManager->ReturnIdObject(numberPoly);
    number.release();
    frameLPoly = NULL;
    frameRPoly = NULL;
    frameCPoly = NULL;
    barPoly = NULL;
    namePoly = NULL;
    numberPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_MultiGauge::move_LifeFrame()
{
    SetFrame(&poly[POLY_FRAME_L], &poly[POLY_FRAME_C], &poly[POLY_FRAME_R], barWidth + frameAdd);

    PolyData *name = &poly[POLY_NAME];
    switch (roomNo) {
    case STAGE_TAKAMATSU:
    case STAGE_SAINANTAN:
        name->ft.texNo = nameTexTakamatsu.texNo;
        copyVec(name->ft.uv, nameTexTakamatsu.uv);
        break;
    case STAGE_NAGASHINO:
        name->ft.texNo = nameTexNagashino.texNo;
        copyVec(name->ft.uv, nameTexNagashino.uv);
        break;
    case STAGE_DEFENCE:
        name->ft.texNo = nameTexDefence.texNo;
        copyVec(name->ft.uv, nameTexDefence.uv);
        break;
    }
}

void cCockpit_MultiGauge::move_LifeBar()
{
    PolyData *bar = &poly[POLY_BAR];

    bar->xywh[2] = gauge / gaugeMax * barWidth;
    switch (roomNo) {
    case STAGE_TAKAMATSU:
    case STAGE_SAINANTAN:
        copyVec(bar->rgba, barColorTakamatsu);
        break;
    case STAGE_NAGASHINO:
    case STAGE_DEFENCE:
        copyVec(bar->rgba, barColor);
        break;
    }

    int isLow = 0;
    switch (roomNo) {
    case STAGE_NAGASHINO:
    case STAGE_DEFENCE:
        isLow = gauge / gaugeMax < 0.2f;
        break;
    }
    if (isLow == 1) {
        ActionPeace act;

        if (lowAction.getAction() == ACTION_END)
            lowAction.setAction(ACTION_START);
        if (!SetAction_Reverse(&lowAction, &act, &lowColor, true, false))
            lowAction.setAction(ACTION_START);
        copyVec(bar->rgba, act.rgba);
    }
}

void cCockpit_MultiGauge::move_number()
{
    switch (roomNo) {
    case STAGE_TAKAMATSU:
    case STAGE_SAINANTAN: {
        cDrawNumber *num = &number;

        num->initFrame();
        num->space = numberSpace;
        f32 width = num->getValueW_int((int)(gauge + 0.01f), numberScaleX, 0);
        num->drawInt((int)(gauge + 0.01f), numberX + width * 0.5f, numberY, numberScaleX, numberScaleY, numberColor, poly[POLY_NUMBER].priority - 1, true, 0,
                       cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        break;
    }
    default:
        number.drawOff();
        break;
    }
}

void cCockpit_MultiGauge::move()
{
    idle();
    number.initFrame();
    if (gaugeOn == 1) {
        drawOn();
        move_LifeFrame();
        move_LifeBar();
        move_number();
        pCockpit->get_Map()->setOffset(0.0f, mapOffsetY);
        if (prevGaugeOn == 0) {
            pCockpit->get_Map()->setALLUpdate();
            pCockpit->get_Map()->move();
        }
    } else {
        drawOff();
        pCockpit->get_Map()->setOffset(0.0f, 0.0f);
        if (prevGaugeOn == 1) {
            pCockpit->get_Map()->setALLUpdate();
            pCockpit->get_Map()->move();
        }
    }
    addFrame();
    update();
    prevGaugeOn = gaugeOn;
    gaugeOn = 0;
}

void cCockpit_MultiGauge::idle()
{
}

void cCockpit_MultiGauge::show()
{
    frameLPoly->resume();
    frameRPoly->resume();
    frameCPoly->resume();
    barPoly->resume();
    namePoly->resume();
    numberPoly->resume();
    number.resume();
}

void cCockpit_MultiGauge::hide()
{
    frameLPoly->hide();
    frameRPoly->hide();
    frameCPoly->hide();
    barPoly->hide();
    namePoly->hide();
    numberPoly->hide();
    number.hide();
}

void cCockpit_MultiGauge::drawOn()
{
    frameLPoly->DrawOn();
    frameRPoly->DrawOn();
    frameCPoly->DrawOn();
    barPoly->DrawOn();
    namePoly->DrawOn();
    numberPoly->DrawOn();
    number.drawOn();
}

void cCockpit_MultiGauge::drawOff()
{
    frameLPoly->DrawOff();
    frameRPoly->DrawOff();
    frameCPoly->DrawOff();
    barPoly->DrawOff();
    namePoly->DrawOff();
    numberPoly->DrawOff();
    number.drawOff();
}

void *cCockpit_MultiGauge::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_MultiGauge::getWorkDataPtr()
{
    return &barWidth;
}

void cCockpit_MultiGauge::update()
{
    base.setPoly(&poly[POLY_BASE]);
    frameLPoly->setPoly(&poly[POLY_FRAME_L]);
    frameRPoly->setPoly(&poly[POLY_FRAME_R]);
    frameCPoly->setPoly(&poly[POLY_FRAME_C]);
    barPoly->setPoly(&poly[POLY_BAR]);
    namePoly->setPoly(&poly[POLY_NAME]);
    numberPoly->setPoly(&poly[POLY_NUMBER]);
    base.update();
    frameLPoly->update();
    frameRPoly->update();
    frameCPoly->update();
    barPoly->update();
    namePoly->update();
    numberPoly->update();
}
