/* The display during a battle: loads its textures and its parts, runs them, and passes messages and effects on to them. */
#include "cObj.h"
#include "cCockpit.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cEffSys.h"
#include "cEmGroupInfo.h"
#include "cGame.h"
#include "cIdBase.h"
#include "cIdDrawManager.h"
#include "cSndSE.h"
#include "cVoice.h"
#include "cVram.h"
#include "global.h"

enum
{
    ROOM_FILE_MAX = 18, /* the stages after these share their files */
    PLAYER_NO_MAX = 16,
    TEX_MAX = 40
};

/* The numbers of the files. */
enum
{
    FILE_COCKPIT_TEX = 47,          /* the textures that are always loaded */
    FILE_COCKPIT_TEX_PL = 48,       /* followed by one for each character */
    FILE_COCKPIT_TEX_ROOM = 64,     /* followed by one for each stage */
    FILE_COCKPIT_TEX_DEFENCE_2 = 83, /* STAGE_DEFENCE for Nobunaga, Nouhime and Ranmaru */
    FILE_COCKPIT_ID = 284,          /* the properties and the work data of all parts */
    FILE_PAUSE_ID = 289,
    FILE_MSG = 907,                 /* the texts, for each character one for each stage */
    FILE_MSG_OTHER = 1233
};

/* The parts in FILE_COCKPIT_ID. */
enum
{
    PARTS_PLAYER_INFO = 0,
    PARTS_CHARACTOR_MESSAGE = 2,
    PARTS_ENEMY_INFO = 3,
    PARTS_KILL_COUNTER = 5,
    PARTS_COMBO_COUNTER = 6,
    PARTS_ITEM_COUNTER = 7,
    PARTS_TACTICS_MESSAGE = 8,
    PARTS_MAP = 9,
    PARTS_ENEMY_GAUGE = 10,
    PARTS_CINEMA_SCOPE = 11,
    PARTS_MULTI_GAUGE = 12,
    PARTS_GET_ITEM = 13,
    PARTS_EVENT = 14,
    PARTS_EVENT_WIN = 15,
    PARTS_EVENT_LOSE = 16,
    PARTS_EVENT_ESC = 17,
    PARTS_ITEM_TIMER = 18,
    PARTS_EVENT_TIMER = 19,
    PARTS_MISSION_PANEL = 20,
    PARTS_DOOR_EVENT = 21,
    PARTS_STOP = 22,
    PARTS_EXP_COUNTER = 23,
    PARTS_PAUSE = 24
};

/* Reads the properties and the work data of a part. */
#define READ_PARTS(no, parts) \
    IDSave_ReadIDPartsData(file, no, parts.getPolyDataPtr(), parts.getPolyNum(), parts.getWorkDataPtr(), parts.getWorkSize())

cCockpit::cCockpit()
{
}

cCockpit::~cCockpit()
{
}

int getMsgDataSet(u32 plNo, u32 roomNo)
{
    if (plNo >= PLAYER_NO_MAX)
        plNo = 0;
    if (roomNo < STAGE_NUM)
        return plNo * ROOM_FILE_MAX + roomNo + FILE_MSG;
    return FILE_MSG_OTHER;
}

COCKPIT_TEX_PL GetCockpitTex_PL(cLoadPack *pack, u32 bossNo)
{
    COCKPIT_TEX_PL tex;
    void *tex0 = pack->get(0);
    void *name = pack->get(bossNo + 1);
    void *face = pack->get(4);

    tex.tex0 = tex0;
    tex.name = name;
    tex.face = face;
    return tex;
}

COCKPIT_TEX_ROOM GetCockpitTex_Room(cLoadPack *pack)
{
    COCKPIT_TEX_ROOM tex;
    void *tex0 = pack->get(0);
    void *tex1 = pack->get(1);
    void *tex2 = pack->get(2);
    void *tex3 = pack->get(3);

    tex.tex[0] = tex0;
    tex.tex[1] = tex1;
    tex.tex[2] = tex2;
    tex.tex[3] = tex3;
    return tex;
}

int cCockpit::getRoomBossNum()
{
    switch (Game.roomNo) {
    case STAGE_KAWANAKAJIMA_A:
    case STAGE_HONNOUJI_A:
    case STAGE_NAGASHINO:
    case STAGE_OKEHAZAMA:
    case STAGE_ANEGAWA:
    case STAGE_XAVIER:
    case STAGE_KAWANAKAJIMA_B:
        return 3;
    case STAGE_SAIHOKUTAN:
    case STAGE_ODAWARA:
    case STAGE_TAKAMATSU:
    case STAGE_SAINANTAN:
    case STAGE_HONNOUJI_B:
    case STAGE_YAMAZAKI:
    case STAGE_DEFENCE:
        return 1;
    case STAGE_KASUGAYAMA:
    case STAGE_MIKATAGAHARA:
    case STAGE_SHIKOKU:
    case STAGE_SURIAGEHARA:
    case STAGE_KAIGAIBAN:
        return 2;
    }
    return 2;
}

void cCockpit::setMsgMargin()
{
    ::setMsgMargin(&msgManager, -3.0f, -10.0f);
}

/* The second argument of registTexure() is the texture number that the parts use, PolyData::ft.texNo. */
void cCockpit::loadFiles()
{
    texManager.init(TEX_MAX);
    {
        cLoadPack pack;

        pack.load(FILE_COCKPIT_TEX, false);
        texManager.registTexure(pack.get(0), 13, VRAM_COCKPIT);
        texManager.registTexure(pack.get(1), 0, VRAM_COCKPIT);
        texManager.registTexure(pack.get(2), 1, VRAM_COCKPIT);
        texManager.registTexure(pack.get(3), 16, VRAM_COCKPIT);
        texManager.registTexure(pack.get(4), 17, VRAM_COCKPIT);
        texManager.registTexure(pack.get(5), 3, VRAM_COCKPIT);
        texManager.registTexure(pack.get(6), 14, VRAM_COCKPIT);
        texManager.registTexure(pack.get(7), 18, VRAM_COCKPIT);
        texManager.registTexure(pack.get(8), 2, VRAM_COCKPIT);
        texManager.registTexure(pack.get(9), 15, VRAM_COCKPIT);
        texManager.registTexure(pack.get(10), 4, VRAM_COCKPIT);
        texManager.registTexure(pack.get(11), 19, VRAM_COCKPIT);
        texManager.registTexure(pack.get(12), 20, VRAM_COCKPIT);
        texManager.registTexure(pack.get(13), 21, VRAM_COCKPIT);
        texManager.registTexure(pack.get(14), 26, VRAM_COCKPIT);
        texManager.registTexure(pack.get(15), 24, VRAM_COCKPIT);
        texManager.registTexure(pack.get(16), 25, VRAM_COCKPIT);
        texManager.registTexure(pack.get(17), 27, VRAM_COCKPIT);
        texManager.registTexure(pack.get(18), 28, VRAM_COCKPIT);
        texManager.registTexure(pack.get(19), 29, VRAM_COCKPIT);
        texManager.registTexure(pack.get(20), 30, VRAM_COCKPIT);
        texManager.registTexure(pack.get(21), 31, VRAM_COCKPIT);
        texManager.registTexure(pack.get(22), 22, VRAM_COCKPIT);
        texManager.registTexure(pack.get(23), 23, VRAM_COCKPIT);
        texManager.registTexure(pack.get(24), 5, VRAM_COCKPIT);
        texManager.registTexure(pack.get(25), 6, VRAM_COCKPIT);
        texManager.registTexure(pack.get(26), 33, VRAM_COCKPIT);
        texManager.registTexure(pack.get(27), 7, VRAM_COCKPIT);
        texManager.registTexure(pack.get(28), 34, VRAM_COCKPIT);
        pack.release();
    }

    u32 bossNo = Game.roomNo < STAGE_NUM ? getRoomBossNum() - 1 : 0;
    u32 plNo;
    if (Game.get_playerNo() < PLAYER_NO_MAX)
        plNo = Game.get_playerNo();
    else
        plNo = 0;
    u32 roomNo;
    if (Game.get_roomNo() < ROOM_FILE_MAX)
        roomNo = Game.get_roomNo();
    else
        roomNo = ROOM_FILE_MAX;
    {
        cLoadPack pack;

        pack.load(FILE_COCKPIT_TEX_PL + plNo, false);
        COCKPIT_TEX_PL tex = GetCockpitTex_PL(&pack, bossNo);
        texManager.registTexure(tex.name, 8, VRAM_COCKPIT);
        texManager.registTexure(tex.face, 9, VRAM_COCKPIT);
        pack.release();
    }
    {
        cLoadPack pack;

        if ((plNo == LORD_NOBUNAGA || plNo == LORD_NOUHIME || plNo == LORD_RANMARU) && roomNo == STAGE_DEFENCE)
            pack.load(FILE_COCKPIT_TEX_DEFENCE_2, false);
        else
            pack.load(FILE_COCKPIT_TEX_ROOM + roomNo, false);
        COCKPIT_TEX_ROOM tex = GetCockpitTex_Room(&pack);
        texManager.registTexure(tex.tex[0], 10, VRAM_COCKPIT);
        texManager.registTexure(tex.tex[1], 11, VRAM_COCKPIT);
        texManager.registTexure(tex.tex[2], 12, VRAM_COCKPIT);
        texManager.registTexure(tex.tex[3], 32, VRAM_COCKPIT);
        pack.release();
    }
    cMsgManager *msg = &msgManager;
    msg->init(0);
    msg->priority = 2;
    msg->loadMsgPack(getMsgDataSet(Game.get_playerNo(), Game.get_roomNo()));
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    setMsgMargin();
    voiceNo = -1;
    playerInfo.setPolyDefault();
    charactorMessage.setPolyDefault();
    killCounter.setPolyDefault();
    itemCounter.setPolyDefault();
    enemyInfo.setPolyDefault();
    enemyGauge.setPolyDefault();
    map.setPolyDefault();
    tacticsMessage.setPolyDefault();
    cinemaScope.setPolyDefault();
    comboCounter.setPolyDefault();
    multiGauge.setPolyDefault();
    getItem.setPolyDefault();
    event.setPolyDefault();
    itemTimer.setPolyDefault();
    eventTimer.setPolyDefault();
    missionPanel.setPolyDefault();
    doorEvent.setPolyDefault();
    expCounter.setPolyDefault();
    stopPicture.setPolyDefault();
    pause.setPolyDefault();
    comboEffect.setPolyDefault();
    loadCockpit();
    loadID.load(FILE_PAUSE_ID);
}

/* Prepares all parts for a new battle, after their data has been loaded. */
void cCockpit::initialize()
{
    seBankNo = Game.get_pRoom()->get_coreBankNo();
    grIdDrawManager->Reset();
    playerInfo.init();
    charactorMessage.init();
    killCounter.init();
    itemCounter.init();
    enemyInfo.init();
    enemyGauge.init();
    map.init();
    tacticsMessage.init();
    cinemaScope.init();
    comboCounter.init();
    multiGauge.init();
    getItem.init();
    event.init();
    itemTimer.init();
    eventTimer.init();
    missionPanel.init();
    doorEvent.init();
    expCounter.init();
    stopPicture.init();
    comboEffect.init();
    pause.init(&loadID);
    loadID.unload();
    map.setALLUpdate();
    isStopped = 0;
    mapHide = 0;
    setEndMsg(MSG_NONE);
    finishMsg = MSG_NONE;
    isFinishMsg = 0;
    if (Flg_ck(Sys.stopFlag, STOP_COCKPIT_DISP)) {
        playerInfo.hide();
        charactorMessage.hide();
        killCounter.hide();
        itemCounter.hide();
        enemyInfo.hide();
        enemyGauge.hide();
        map.hide();
        tacticsMessage.hide();
        cinemaScope.hide();
        comboCounter.hide();
        multiGauge.hide();
        getItem.hide();
        event.hide();
        itemTimer.hide();
        eventTimer.hide();
        missionPanel.hide();
        doorEvent.hide();
        expCounter.hide();
        stopPicture.hide();
        comboEffect.hide();
        cinemaScope.hide();
    }
}

void cCockpit::stop()
{
    isStopped = 1;
}

void cCockpit::resume()
{
    isStopped = 0;
}

void cCockpit::playSE(u32 no, int kind)
{
    SndSE.seReq2D(seBankNo, no, kind);
}

void cCockpit::playEffect(u32 no, f32 *pos, u32 kind)
{
    if (Flg_ck(Sys.stopFlag, STOP_COCKPIT))
        return;

    VEC effectPos;
    copyVec(effectPos, pos);
    effectPos[1] *= 0.5f;
    effectPos[2] = 0.0f;
    effectPos[3] = 0.0f;
    effect_sys.emi_set(no, effectPos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 0);
}

void cCockpit::playEffectID(u32 no, f32 *pos, s8 priority, u32 kind)
{
    if (Flg_ck(Sys.stopFlag, STOP_COCKPIT))
        return;

    VEC effectPos;
    copyVec(effectPos, pos);
    effectPos[1] *= 0.5f;
    effectPos[2] = 0.0f;
    effectPos[3] = 0.0f;
    effect_sys.emi_set_cockpit(no, effectPos, NULL, NULL, NULL, priority, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 0);
}

void cCockpit::hideEffect(u32 no, u32 kind)
{
    effect_sys.eff_disp(0, no, kind, NULL, NULL);
}

void cCockpit::resumeEffect(u32 no, u32 kind)
{
    effect_sys.eff_disp(1, no, kind, NULL, NULL);
}

void cCockpit::deleteEffect(u32 no, u32 kind)
{
    effect_sys.eff_del(no, kind, NULL, NULL, 0);
}

void cCockpit::hideALLCockpitEffect()
{
    hideEffect(EFFECT_ALL, EFFECT_KIND);
}

void cCockpit::resumeALLCockpitEffect()
{
    resumeEffect(EFFECT_ALL, EFFECT_KIND);
}

void cCockpit::hideALLCockpit(bool isStopToo)
{
    if (isStopToo == true)
        Flg_on(Sys.stopFlag, STOP_COCKPIT);
    Flg_on(Sys.stopFlag, STOP_COCKPIT_DISP);
    Flg_on(Sys.stopFlag, STOP_MESSAGE_2);
    Flg_on(Sys.stopFlag, STOP_MESSAGE_DISP);
    hideALLCockpitEffect();
}

void cCockpit::resumeALLCockpit(bool isStopToo)
{
    if (isStopToo == true)
        Flg_off(Sys.stopFlag, STOP_COCKPIT);
    Flg_off(Sys.stopFlag, STOP_COCKPIT_DISP);
    Flg_off(Sys.stopFlag, STOP_MESSAGE_2);
    Flg_off(Sys.stopFlag, STOP_MESSAGE_DISP);
    resumeALLCockpitEffect();
}

void cCockpit::setPause()
{
    pause.setPause();
}

int cCockpit::isEndPause()
{
    return pause.isEndPause();
}

int cCockpit::isSelectBackTitle()
{
    return pause.isSelectBackTitle();
}

int cCockpit::isALLEventInitOK()
{
    if (cinemaScope.EvName_isInitOK() == 1 && cinemaScope.CinemaScopeEv_isInitOK() == 1 && event.isInitOK() == 1 &&
        missionPanel.MissionPanel_isInitOK() == 1 && doorEvent.DoorEvent_isInitOK() == 1)
        return 1;
    return 0;
}

void cCockpit::setMapWall(u32 no, f32 *pos, f32 angle, bool isGenerate)
{
    if (isGenerate == true)
        setMapGenerate(pos, POINT_COLOR_WALL);
    map.setEffect(no, pos, cCockpit_Map::EFFECT_WALL, POINT_COLOR_NONE, angle);
}

void cCockpit::endMapWall(u32 no, bool isDelete)
{
    if (isDelete == true) {
        VEC pos;

        map.getEffectPos3D(no, cCockpit_Map::EFFECT_WALL, pos);
        setMapDelete(pos, POINT_COLOR_WALL);
    }
    map.endEffect(no, cCockpit_Map::EFFECT_WALL);
}

void cCockpit::setMapBlink(u32 no, f32 *pos, PointColor color)
{
    map.setEffect(no, pos, cCockpit_Map::EFFECT_BLINK, color, 0.0f);
}

void cCockpit::endMapBlink(u32 no)
{
    map.endEffect(no, cCockpit_Map::EFFECT_BLINK);
}

void cCockpit::setMapBlink2(u32 no, f32 *pos, PointColor color)
{
    map.setEffect(no, pos, cCockpit_Map::EFFECT_BLINK2, color, 0.0f);
}

void cCockpit::endMapBlink2(u32 no)
{
    map.endEffect(no, cCockpit_Map::EFFECT_BLINK2);
}

void cCockpit::setMapGoal(u32 no, f32 *pos)
{
    map.setEffect(no, pos, cCockpit_Map::EFFECT_GOAL, POINT_COLOR_NONE, 0.0f);
}

void cCockpit::endMapGoal(u32 no)
{
    map.endEffect(no, cCockpit_Map::EFFECT_GOAL);
}

void cCockpit::setMapCouple(u32 unitNo, f32 *pos)
{
    map.setEffect(unitNo, pos, cCockpit_Map::EFFECT_COUPLE, POINT_COLOR_NONE, 0.0f);
}

void cCockpit::endMapCouple(u32 unitNo)
{
    map.endEffect(unitNo, cCockpit_Map::EFFECT_COUPLE);
}

void cCockpit::setMapGenerate(f32 *pos, PointColor color)
{
    map.setEffect(cCockpit_Map::EFFECT_NO_NONE, pos, cCockpit_Map::EFFECT_GENERATE, color, 0.0f);
}

void cCockpit::setMapDelete(f32 *pos, PointColor color)
{
    map.setEffect(cCockpit_Map::EFFECT_NO_NONE, pos, cCockpit_Map::EFFECT_DELETE, color, 0.0f);
}

void cCockpit::resetMapPos(u32 no, f32 *pos, u8 kind)
{
    map.resetEffectPos(no, pos, kind);
}

int cCockpit::sendMsg(u16 no, u16 nextNo, u16 unitNo)
{
    if (Flg_ck(Sys.debugFlag, DBG_STOP_MESSAGE))
        return 1;
    if (Flg_ck(Sys.stopFlag, STOP_MESSAGE_2))
        return 1;
    if (isFinishMsg == 1)
        return 1;
    if (no >= msgManager.msgDat.getHeader()->lineNum && nextNo >= msgManager.msgDat.getHeader()->lineNum)
        return 0;

    int priority = msgManager.getMsgPriority(no);
    if (priority < 0 && (msgQue.getRegistNum() > 0 || msgPlay == 1))
        return 1;

    u16 id;
    u16 quePriority;
    u16 behindNo;
    u16 behindUnitNo;
    if (no != MSG_NONE) {
        id = no;
        quePriority = priority;
        behindNo = nextNo;
        behindUnitNo = unitNo;
    } else {
        id = nextNo;
        quePriority = cQue::PRIORITY_TOP;
        behindNo = MSG_NONE;
        behindUnitNo = MSG_NONE;
    }
    return msgQue.push(id, quePriority, behindNo, behindUnitNo) != 0;
}

/* Starts the next waiting message when no other one is running. param0 of the entry is the message that follows it, param1 a unit that
   blinks on the map for a while. */
void cCockpit::executeMsg()
{
    int isStacked = msgQue.getRegistNum() > 0;

    if (msgPlay == 0 && isStacked) {
        QUE_ITEM item;

        item = msgQue.pop();

        if (item.id == finishMsg)
            clearMsg();
        if (item.param0 != MSG_NONE)
            sendMsg(MSG_NONE, item.param0, MSG_NONE);
        if (item.id == finishMsg)
            isFinishMsg = 1;
        if (item.param1 != MSG_NONE) {
            VEC pos;
            u32 side;

            if (pEmGroupInfo->getUnitPos_NaviMap(item.param1, pos, side)) {
                PointColor color = POINT_COLOR_FRIEND;
                if (side != cEmGroupInfo::SIDE_FRIEND)
                    color = side != cEmGroupInfo::SIDE_ENEMY ? POINT_COLOR_NONE : POINT_COLOR_ENEMY;
                map.setEffect(item.param1, pos, cCockpit_Map::EFFECT_BLINK2, color, 0.0f);
            }
        }

        MsgType type = msgManager.getMsgType(item.id);
        switch (type.kind) {
        case MsgType::KIND_TALK:
            charactorMessage.PopMessage(item.id);
            setStartMsg(item.id);
            break;
        case MsgType::KIND_TACTICS:
            tacticsMessage.PopMessage(item.id);
            setStartMsg(item.id);
            break;
        case MsgType::KIND_TACTICS_2:
            tacticsMessage.PopMessage(item.id);
            setStartMsg(item.id);
            break;
        case MsgType::KIND_VOICE:
            setStartMsg(item.id);
            setMsgVoice(type.type4.param[0], type.type4.param[1]);
            break;
        }
    }
}

int cCockpit::isMsgStacked(u16 no)
{
    if (no == MSG_NONE) {
        if (msgQue.getRegistNum() > 0)
            return 1;
        return msgPlay == 1;
    }
    if (msgPlay == 1 && msgNo == no)
        return 1;
    for (int i = 0; i < msgQue.getRegistNum(); i++) {
        QUE_ITEM *item = msgQue.getQueItem(i);
        if (item->id != MSG_NONE && item->id == no)
            return 1;
        if (item->param0 != MSG_NONE && item->param0 == no)
            return 1;
    }
    return 0;
}

void cCockpit::setStartMsg(u16 no)
{
    msgNo = no;
    msgPlay = 1;
}

void cCockpit::setEndMsg(u16 no)
{
    endMsgNo = no;
    msgPlay = 0;
}

int cCockpit::getEndMsgNo()
{
    return endMsgNo;
}

void cCockpit::clearMsg()
{
    msgQue.init();
}

void cCockpit::setMsgVoice(s16 charaNo, s16 no)
{
    voiceChara = charaNo;
    voiceNo = no;
    Voice.playVoice(charaNo, no, 0, 100);
}

int cCockpit::playMsgVoice()
{
    if (voiceChara != -1) {
        if (Voice.isPlayingVoice(voiceChara, voiceNo) == cADX::CHANNEL_NONE) {
            setEndMsg(msgNo);
            voiceChara = -1;
            voiceNo = -1;
            return 0;
        }
        return 1;
    }
    voiceChara = -1;
    voiceNo = -1;
    return 0;
}

int cCockpit::setMsgAndUnitEffect(u16 no, u32 unitNo)
{
    return sendMsg(no, MSG_NONE, unitNo);
}

/* One frame of the display: runs the parts, then shows or hides them by the flags in Sys.stopFlag. During the pause only the map and the
   pause screen run on. */
void cCockpit::main()
{
    msgManager.startMsg();
    endMsgNo = MSG_NONE;
    map.initMoveFlag();
    enemyGauge.initFrame();
    enemyGauge.move();
    if (!Flg_ck(Sys.stopFlag, STOP_MESSAGE_2)) {
        executeMsg();
        charactorMessage.move();
        tacticsMessage.move();
    }
    event.move();
    missionPanel.move();
    doorEvent.move();
    if (!Flg_ck(Sys.stopFlag, STOP_CINESCO))
        cinemaScope.move();
    cinemaScope.move_BlackOut();
    if (!Flg_ck(Sys.sysFlag, SYS_PAD_DISCONNECT))
        pause.move();
    if (!Flg_ck(Sys.stopFlag, STOP_COCKPIT)) {
        if (!isStopped) {
            playerInfo.move();
            killCounter.move();
            itemCounter.move();
            enemyInfo.move();
            comboCounter.move();
            multiGauge.move();
            getItem.move();
            itemTimer.move();
            eventTimer.move();
            expCounter.move();
            stopPicture.move();
            comboEffect.move();
            map.move();
            playMsgVoice();
        }
    } else if (!Flg_ck(Sys.sysFlag, SYS_PAD_DISCONNECT) && Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
        map.move();
    }

    if (!Flg_ck(Sys.stopFlag, STOP_COCKPIT_DISP)) {
        playerInfo.show();
        charactorMessage.show();
        killCounter.show();
        itemCounter.show();
        enemyInfo.show();
        enemyGauge.show();
        tacticsMessage.show();
        comboCounter.show();
        multiGauge.show();
        getItem.show();
        itemTimer.show();
        eventTimer.show();
        expCounter.show();
        stopPicture.show();
        comboEffect.show();
        if (!mapHide)
            map.show();
    } else {
        playerInfo.hide();
        charactorMessage.hide();
        killCounter.hide();
        itemCounter.hide();
        enemyInfo.hide();
        enemyGauge.hide();
        tacticsMessage.hide();
        comboCounter.hide();
        multiGauge.hide();
        getItem.hide();
        itemTimer.hide();
        eventTimer.hide();
        expCounter.hide();
        stopPicture.hide();
        comboEffect.hide();
        if (!Flg_ck(Sys.sysFlag, SYS_PAUSE))
            map.hide();
        else if (mapHide == 1)
            map.hide();
    }
    event.show();
    missionPanel.show();
    doorEvent.show();
    if (!Flg_ck(Sys.stopFlag, STOP_CINESCO_DISP))
        cinemaScope.show();
    else
        cinemaScope.hide();
    if (!Flg_ck(Sys.stopFlag, STOP_MESSAGE_DISP)) {
        charactorMessage.show();
        tacticsMessage.show();
        charactorMessage.setDrawMessage(true);
        tacticsMessage.setDrawMessage(true);
    } else {
        charactorMessage.hide();
        tacticsMessage.hide();
        charactorMessage.setDrawMessage(false);
        tacticsMessage.setDrawMessage(false);
    }
}

void cCockpit::updateEditData()
{
}

void cCockpit::show()
{
    playerInfo.show();
    charactorMessage.show();
    killCounter.show();
    itemCounter.show();
    enemyInfo.show();
    enemyGauge.show();
    map.show();
    tacticsMessage.show();
    comboCounter.show();
    multiGauge.show();
    getItem.show();
    itemTimer.show();
    eventTimer.show();
    expCounter.show();
    stopPicture.show();
    comboEffect.show();
    event.show();
    missionPanel.show();
    cinemaScope.show();
    cinemaScope.showCurtain();
}

void cCockpit::hide()
{
    playerInfo.hide();
    charactorMessage.hide();
    killCounter.hide();
    itemCounter.hide();
    enemyInfo.hide();
    enemyGauge.hide();
    map.hide();
    tacticsMessage.hide();
    comboCounter.hide();
    multiGauge.hide();
    getItem.hide();
    itemTimer.hide();
    eventTimer.hide();
    expCounter.hide();
    stopPicture.hide();
    comboEffect.hide();
    event.hide();
    missionPanel.hide();
    cinemaScope.hide();
    cinemaScope.hideCurtain();
}

void cCockpit::release()
{
    playerInfo.release();
    charactorMessage.release();
    killCounter.release();
    itemCounter.release();
    enemyInfo.release();
    enemyGauge.release();
    map.release();
    tacticsMessage.release();
    comboCounter.release();
    multiGauge.release();
    getItem.release();
    itemTimer.release();
    eventTimer.release();
    expCounter.release();
    stopPicture.release();
    comboEffect.release();
    event.release();
    missionPanel.release();
    doorEvent.release();
    cinemaScope.release();
    pause.release();
    msgManager.release();
}

int cCockpit::loadCockpit()
{
    void *file = NULL;

    if (!IDSave_LoadOpen(FILE_COCKPIT_ID, &file))
        return 0;
    READ_PARTS(PARTS_PLAYER_INFO, playerInfo);
    READ_PARTS(PARTS_CHARACTOR_MESSAGE, charactorMessage);
    READ_PARTS(PARTS_ENEMY_INFO, enemyInfo);
    READ_PARTS(PARTS_KILL_COUNTER, killCounter);
    READ_PARTS(PARTS_COMBO_COUNTER, comboCounter);
    READ_PARTS(PARTS_ITEM_COUNTER, itemCounter);
    READ_PARTS(PARTS_TACTICS_MESSAGE, tacticsMessage);
    READ_PARTS(PARTS_MAP, map);
    READ_PARTS(PARTS_ENEMY_GAUGE, enemyGauge);
    READ_PARTS(PARTS_CINEMA_SCOPE, cinemaScope);
    READ_PARTS(PARTS_MULTI_GAUGE, multiGauge);
    READ_PARTS(PARTS_GET_ITEM, getItem);
    READ_PARTS(PARTS_EVENT, event);
    IDSave_ReadIDPartsData(file, PARTS_EVENT_WIN, event.getPolyDataPtr_win(), event.getPolyNum_win(), event.getWorkDataPtr_win(),
                           event.getWorkSize_win());
    IDSave_ReadIDPartsData(file, PARTS_EVENT_LOSE, event.getPolyDataPtr_lose(), event.getPolyNum_lose(), event.getWorkDataPtr_lose(),
                           event.getWorkSize_lose());
    IDSave_ReadIDPartsData(file, PARTS_EVENT_ESC, event.getPolyDataPtr_esc(), event.getPolyNum_esc(), event.getWorkDataPtr_esc(),
                           event.getWorkSize_esc());
    READ_PARTS(PARTS_ITEM_TIMER, itemTimer);
    READ_PARTS(PARTS_EVENT_TIMER, eventTimer);
    READ_PARTS(PARTS_MISSION_PANEL, missionPanel);
    READ_PARTS(PARTS_DOOR_EVENT, doorEvent);
    READ_PARTS(PARTS_STOP, stopPicture);
    READ_PARTS(PARTS_EXP_COUNTER, expCounter);
    READ_PARTS(PARTS_PAUSE, pause);
    IDSave_LoadClose(&file);
    return 1;
}
