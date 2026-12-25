/* Plays the cutscenes: loads their files, moves the models and the camera, plays the music, and restores the battle
   afterwards. */
#include "cEvent.h"
#include "cScrSet.h"
#include "cCamera.h"
#include "cCloth.h"
#include "cEffSys.h"
#include "cEm35.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cEmWep.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cMemory.h"
#include "cPartsMangager.h"
#include "cPlWep.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cScroll.h"
#include "cSequence.h"
#include "cSetEff.h"
#include "cSndSE.h"
#include "cVib.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "hdd.h"
#include "pad.h"
#include "RoomBase.h"

#define SOURCE_FILE "D:/muhon/prog/cEvent.cpp"

enum
{
    FILE_VIB = 0x958,       /* the first file with vibrations */
    FILE_CINEMA_TEX = 0x11A,
    LIGHT_CHR_NUM = 23,
    STREAM_WAIT_MAX = 600,  /* the frames after which a cutscene starts without its music */
    SE_DOOR = 207,          /* a sound of cEmCtrl::seBankNo */
    FLOOR_ALL = 0xFFFF     /* for GetPosY(): every kind of ground */
};

/* The numbers of effects that end before their cutscene */
enum
{
    EFF_HONNOUJI_A = 321
};

/* The cutscenes with a special case, by their camera: the first looks at a point above the player, the effects of the others
   end before the cutscene. */
enum
{
    CAMERA_VIEW_OFFSET = 0x743,
    CAMERA_744 = 0x744,
    CAMERA_91D = 0x91D
};

/* Whether the bars above and below the image are shown: not when the player has lost. */
inline int evtCockpitCinemaScope(int type)
{
    if (type != EVENT_PLAYER_LOSE)
        return 1;
    return 0;
}

inline void setLightPos(f32 *to, f32 *from)
{
    copyVec(to, from);
}

cEvent Event;

/* How the image of a door moves (DoorEventType), by its number. */
int door_evt_type[43] = {
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2
};

/* The first motion file for the cutscenes of each character; the motions and the sequence of a set follow each other.
   Set 2 (motFile of a line) is for the cutscene after a cleared stage, 3 for the one in which the player is defeated, the others for the
   character as an enemy. */
int event_mot_index[22] = {
    0x754, 0x75E, 0x766, 0x76E, 0x776, 0x77E, 0x786, 0x78E, 0x796, 0x79E, 0x7A8,
    0x7B0, 0x7B8, 0x7C0, 0x7C8, 0x7D0, 0x7DA, 0x7E2, 0x7EA, 0x7F2, 0x7FA, 0x7B0
};

cEvent::cEvent()
{
    playing = 0;
    modelNum = 0;
}

cEvent::~cEvent()
{
}

/* Resets the state of the loading. */
void cEvent::evtDataLoadInit()
{
    streamWait = 0;
    ending = 0;
    loadErrorCnt = 0;
    loadSubId = 0;
    loadSubState = 0;
    camLoadState = 0;
    camLoadId = 0;
    loadState = 0;
    loadId = 0;
    loadCnt = 0;
    field_0x92c = 0;
    motFileNum = 0;
    useCockpit = 0;
    useDoor = 0;
    useCinemaScope = 0;
    endState = 0;
    field_0x954 = 0;
    moveState = 0;
    channel = cADX::CHANNEL_NUM;
    cameraNo = CAMERA_NONE;
}

/* Returns 1 when everything is loaded. */
int cEvent::evtDataLoad(u32 no)
{
    u32 size;
    u32 i;
    u32 j;
    u32 num;
    u32 *sound;
    u32 tex;

    switch (loadState) {
    case 0: /* loads the command list */
        loadId = Adx.asyncReadAlloc(no, cMemory::HEAP_DEFAULT);
        if (loadId < -1) {
            loadErrorCnt++;
            return 0;
        }
        loadErrorCnt = 0;
        loadState++;
        /* fall through */
    case 1: /* until it is loaded */
        if (Adx.isAsyncReadAllocEnd(loadId, (void **)&file[0].list, &size) != 1)
            return 0;
        loadState++;
        break;
    case 2: /* loads the sound file */
        loadId = Adx.asyncReadAlloc(no + 1, cMemory::HEAP_DEFAULT);
        if (loadId < -1) {
            loadErrorCnt++;
            return 0;
        }
        loadErrorCnt = 0;
        loadState++;
        /* fall through */
    case 3: /* until it is loaded, then reads the number of the vibration file from it */
        if (Adx.isAsyncReadAllocEnd(loadId, (void **)&file[0].sound, &size) != 1)
            return 0;
        loadState++;
        /* lists, each with its length in front: three of effects, one of music, one of vibration */
        sound = file[0].sound;
        sound++;
        for (i = 0; i < 3; i++) {
            num = *sound++;
            for (j = 0; j < num; j++)
                sound++;
        }
        num = *sound++;
        for (j = 0; j < num; j++)
            sound++;
        file[0].vibNum = *sound++;
        if (file[0].vibNum)
            file[0].vibNo = *sound;
        else
            file[0].vibNo = 0xFFFFFFFF;
        break;
    case 4: /* loads the vibration file, if there is one */
        if (!file[0].vibNum) {
            loadSubState = 0;
            loadState++;
        } else {
            switch (loadSubState) {
            case 0:
                loadSubId = Adx.asyncReadAlloc(file[0].vibNo + FILE_VIB, cMemory::HEAP_DEFAULT);
                if (loadSubId < -1) {
                    loadErrorCnt++;
                    return 0;
                }
                loadErrorCnt = 0;
                loadSubState++;
                /* fall through */
            case 1:
                if (Adx.isAsyncReadAllocEnd(loadSubId, (void **)&file[0].vib, &size) != 1)
                    return 0;
                loadSubState = 0;
                loadSubId = 0;
                loadState++;
                break;
            }
            break;
        }
        /* fall through */
    case 5: /* goes through the commands and notes what they need */
        file[0].list->work = (EVT_WORK *)(file[0].list + 1);
        evtDataLoadSub(file[0].list);
        loadState++;
        loadSubState = 0;
        motFileCnt = 0;
        if (!useCockpit)
            useCinemaScope = 1;
        if (!motFileNum) {
            loadState++;
            break;
        }
        /* fall through */
    case 6: /* loads the motions and their sequences */
        switch (loadSubState) {
        case 0: /* the next motion file */
            loadSubId = Adx.asyncReadAlloc(motFile[motFileCnt].motFileNo, cMemory::HEAP_DEFAULT);
            if (loadSubId < -1) {
                loadErrorCnt++;
                return 0;
            }
            loadErrorCnt = 0;
            loadSubState++;
            /* fall through */
        case 1: /* until it is loaded */
            if (Adx.isAsyncReadAllocEnd(loadSubId, &motFile[motFileCnt].mot, &size) == 1)
                loadSubState++;
            break;
        case 2: /* its sequence */
            loadSubId = Adx.asyncReadAlloc(motFile[motFileCnt].seqFileNo, cMemory::HEAP_DEFAULT);
            if (loadSubId < -1) {
                loadErrorCnt++;
                return 0;
            }
            loadErrorCnt = 0;
            loadSubState++;
            /* fall through */
        case 3: /* until it is loaded; more files = 0 */
            if (Adx.isAsyncReadAllocEnd(loadSubId, &motFile[motFileCnt].seq, &size) != 1)
                return 0;
            motFileCnt++;
            if (motFileCnt < motFileNum)
                loadSubState = 0;
            else
                loadSubState++;
            break;
        case 4: /* all are loaded */
            if (useCockpit == 1) {
                motFileCnt = 0;
                loadSubState = 0;
                loadState++;
            } else {
                motFileCnt = 0;
                loadSubState = 0;
                loadState += 2;
            }
            break;
        }
        break;
    case 7: /* prepares the cockpit, if a command uses it */
        if (!useCockpit) {
            motFileCnt = 0;
            loadSubState = 0;
            loadState++;
        } else {
            switch (loadSubState) {
            case 0: /* its event display */
                if (!Game.get_pRoom()->get_pCockpit()->get_Event()->initEvent((EventType)cockpitType, cockpitNo))
                    return 0;
                loadSubState++;
                /* fall through */
            case 1: /* until it is ready */
                if (Game.get_pRoom()->get_pCockpit()->get_Event()->isEndInit() != 1)
                    return 0;
                loadSubState++;
                break;
            case 2: /* its bars above and below the image */
                if (!Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv_init(cockpitNo))
                    return 0;
                loadSubState++;
                /* fall through */
            case 3: /* until they are ready */
                if (Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv_isEndInit() != 1)
                    return 0;
                loadState++;
                break;
            }
            break;
        }
        /* fall through */
    case 8: /* prepares the door, if a command uses it */
        if (!useDoor) {
            loadSubState = 0;
            loadState++;
        } else {
            switch (loadSubState) {
            case 0:
                Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEvent_init(doorNo, (DoorEventType)doorType);
                loadSubState++;
                /* fall through */
            case 1:
                if (Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEvent_isEndInit() != 1)
                    return 0;
                loadSubState = 0;
                loadState++;
                break;
            }
            break;
        }
        /* fall through */
    case 9: /* loads the texture of the cinema scope, if it is used */
        if (useCinemaScope) {
            if (!useDoor)
                tex = 1;
            else
                tex = doorNo >= 30;
            switch (loadSubState) {
            case 0:
                loadId = Adx.asyncReadAlloc(FILE_CINEMA_TEX + tex, cMemory::HEAP_DEFAULT);
                if (loadId < -1) {
                    loadErrorCnt++;
                    return 0;
                }
                loadErrorCnt = 0;
                loadSubState++;
                /* fall through */
            case 1:
                if (Adx.isAsyncReadAllocEnd(loadId, &cinemaTex, &size) != 1)
                    return 0;
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv2_init(cinemaTex, FILE_CINEMA_TEX + tex);
                return 1;
            }
            break;
        }
        return 1;
    }
    return 0;
}

/* Looks for what the commands of the cutscene need: motion files, the cockpit, the door. */
int cEvent::evtDataLoadSub(EVENT_COMMAND_LIST *list)
{
    if (playing) {
        evtExit();
        if (cinemaTex) {
            Memory.freeHeap(cinemaTex, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 564);
            cinemaTex = NULL;
        }
    }
    work = list->work;
    for (u32 i = 0; i < MODEL_MAX; i++) {
        motFile[i].motFileNo = 0;
        motFile[i].motFile = 0;
        motFile[i].emId = 0;
        motFile[i].mot = NULL;
        motFile[i].seq = NULL;
    }
    modelNum = 0;
    loadCnt++;
    for (EVT_WORK *w = work; w->cmd != EVT_CMD_END; w++) {
        switch (w->cmd) {
        case EVT_CMD_MDL:
            loadPkmSet(w);
            break;
        case EVT_CMD_SCR_MDL:
        case EVT_CMD_2:
        case EVT_CMD_MSG:
        case EVT_CMD_FLAG_ON:
        case EVT_CMD_FLAG_OFF:
        case EVT_CMD_SCR_SHOW:
        case EVT_CMD_SCR_HIDE:
            break;
        case EVT_CMD_COCKPIT:
            if (w->kind)
                cockpitType = w->kind - 1;
            else
                cockpitType = EVENT_BOSS_APPEAR;
            cockpitNo = w->no;
            useCockpit = 1;
            break;
        case EVT_CMD_DOOR:
            if (w->kind)
                doorNo = w->kind;
            else
                doorNo = w->no;
            doorType = door_evt_type[doorNo];
            useDoor = 1;
            break;
        case EVT_CMD_END:
            break;
        }
    }
    return 0;
}

void cEvent::evtCall(u32)
{
}

void cEvent::evtCallAtPos(u32, u32 cameraNo, f32 *pos)
{
    copyVec(this->pos, pos);
    this->cameraNo = cameraNo;
    evtSet(file[0].list);
}

/* Returns 1 when the camera of the cutscene is loaded. */
int cEvent::evtCamDataLoad(u32 no)
{
    u32 size;

    switch (camLoadState) {
    case 0: /* starts loading */
        camLoadId = Adx.asyncReadAlloc(no, cMemory::HEAP_DEFAULT);
        if (camLoadId < -1) {
            loadErrorCnt++;
            return 0;
        }
        loadErrorCnt = 0;
        camLoadState++;
        /* fall through */
    case 1: /* until it is loaded */
        if (Adx.isAsyncReadAllocEnd(camLoadId, (void **)&camFile[0].data, &size) != 1)
            return 0;
        camLoadState = 0;
        return 1;
    }
    return 0;
}

void cEvent::evtCamDataLoadBlock(u32 no)
{
    camFile[0].no = no;
    camFile[0].data = (u8 *)FileReadAlloc(no, cMemory::HEAP_DEFAULT, NULL);
}

void cEvent::evtCamFree()
{
    if (camFile[0].data) {
        Memory.freeHeap(camFile[0].data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 761);
        camFile[0].data = NULL;
    }
}

void cEvent::evtCamCallAtPos(u32 no, f32 *pos)
{
    if (no == CAMERA_VIEW_OFFSET) {
        VEC offset = { 0.0f, 8.0f, 0.0f, 1.0f };
        CamWork.ReqEventCameraViewOffset(camFile[0].data, offset);
    } else {
        CamWork.ReqEventCameraAtPos(camFile[0].data, pos);
    }
}

void cEvent::evtSet(EVENT_COMMAND_LIST *list)
{
    playing = 1;
    work = list->work;
    playing = 1; /* FAKE: set a second time; no code comes from it, but without it other registers are used */
    frame = 0;
    endFrame = list->endFrame;
    for (u32 i = 0; i < MODEL_MAX; i++) {
        model[i].motIdx = 0;
        model[i].loopCnt = 1;
        model[i].em = NULL;
        model[i].scrMdl = NULL;
        model[i].mot = NULL;
        model[i].seq = NULL;
        model[i].motFileNo = EVT_FILE_NONE;
        model[i].partner = NULL;
        model[i].motSet = 0;
    }
}

void *cEvent::getPkmPtr(u32 fileNo)
{
    for (u32 i = 0; i < motFileNum; i++) {
        if (motFile[i].motFileNo == fileNo)
            return motFile[i].mot;
    }
    return NULL;
}

void *cEvent::getPksPtr(u32 fileNo)
{
    for (u32 i = 0; i < motFileNum; i++) {
        if (motFile[i].seqFileNo == fileNo)
            return motFile[i].seq;
    }
    return NULL;
}

/* Lists the motion files that an entry of the cutscene needs, each file only once. */
void cEvent::loadPkmSet(EVT_WORK *w)
{
    u32 i;

    switch (w->mdlKind) {
    case EVT_MDL_PLAYER:
        if (w->motFile) {
            for (i = 0; i < motFileNum; i++) {
                if (motFile[i].motFileNo == event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2)
                    break;
            }
            if (motFileNum == i) {
                motFile[motFileNum].motFileNo = event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2;
                motFile[motFileNum].seqFileNo = event_mot_index[PlCtrl.pPl->getId()] + ((w->motFile - 1) * 2 + 1);
                motFile[motFileNum].motFile = w->motFile;
                motFile[motFileNum].emId = PlCtrl.pPl->getId();
                motFileNum++;
            }
        }
        break;
    case EVT_MDL_ENEMY:
        if (w->motFile) {
            cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(w->no);
            if (!(info->flag & cEmGroupInfo::EM_INFO_NO_DEL))
                pEmGroupInfo->evtEmWorkCreate_Unique_em_id(w->no);
            u32 id = info->em->getId();
            id = id >= EM_ID_PL_TOP ? id - EM_ID_PL_TOP : id;
            for (i = 0; i < motFileNum; i++) {
                if (motFile[i].motFileNo == event_mot_index[id] + (w->motFile - 1) * 2)
                    break;
            }
            if (motFileNum == i) {
                motFile[i].motFileNo = event_mot_index[id] + (w->motFile - 1) * 2;
                motFile[motFileNum].seqFileNo = event_mot_index[id] + ((w->motFile - 1) * 2 + 1);
                motFile[motFileNum].motFile = w->motFile;
                motFile[motFileNum].emId = id;
                motFileNum++;
            }
        }
        break;
    }
}

/* Adds the player or an enemy to the cutscene and starts the first motion. */
void cEvent::evtObjMdlInit(EVT_WORK *w)
{
    u32 i;

    switch (w->mdlKind) {
    case EVT_MDL_PLAYER:
        model[modelNum].em = PlCtrl.pPl;
        PlCtrl.pPl->Show();
        effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, PlCtrl.pPl, 0);
        if (!w->motFile) {
            model[modelNum].mot = PlCtrl.pPl->motionPtr;
            model[modelNum].seq = PlCtrl.pPl->sequencePtr;
        } else {
            for (i = 0; i < modelNum; i++) {
                if (model[i].motFileNo == event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2)
                    break;
            }
            if (i == modelNum) {
                model[modelNum].motFileNo = event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2;
                model[modelNum].mot = getPkmPtr(event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2);
                model[modelNum].seq = getPksPtr(event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2 + 1);
                pkMtnALLOffsetToPhysicalAddress(model[modelNum].mot);
                if (model[modelNum].seq)
                    pkSeqOffsetToPhysicalAddress(model[modelNum].seq);
            } else {
                model[modelNum].motFileNo = EVT_FILE_NONE;
                model[modelNum].mot = model[i].mot;
                model[modelNum].seq = model[i].seq;
            }
        }
        PlCtrl.pPl->set_eventMotionData(model[modelNum].mot, model[modelNum].seq, w->motNo, w->motLoop, w->motNum, model[modelNum].motFileNo);
        PlCtrl.pPl->evtStart();
        if (PlCtrl.pPl->clothInfoTbl) {
            for (int j = 0; j < PlCtrl.pPl->clothNum; j++)
                PenClothReset(PlCtrl.pPl, &PlCtrl.pPl->clothInfoTbl[j]);
        }
        break;
    case EVT_MDL_ENEMY: {
        PlCtrl.pPl->Hide();
        cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(w->no);
        pEmGroupInfo->evtEmWorkCreate_Unique_em_id(w->no);
        model[modelNum].em = info->em;
        if (!w->motFile) {
            model[modelNum].mot = info->em->motionPtr;
            model[modelNum].seq = info->em->sequencePtr;
        } else {
            u32 id = info->em->getId();
            id = id >= EM_ID_PL_TOP ? id - EM_ID_PL_TOP : id;
            for (i = 0; i < modelNum; i++) {
                if (model[i].motFileNo == event_mot_index[id] + (w->motFile - 1) * 2)
                    break;
            }
            if (i == modelNum) {
                model[i].motFileNo = event_mot_index[id] + (w->motFile - 1) * 2;
                model[modelNum].mot = getPkmPtr(event_mot_index[id] + (w->motFile - 1) * 2);
                model[modelNum].seq = getPksPtr(event_mot_index[id] + (w->motFile - 1) * 2 + 1);
                pkMtnALLOffsetToPhysicalAddress(model[modelNum].mot);
                if (model[modelNum].seq)
                    pkSeqOffsetToPhysicalAddress(model[modelNum].seq);
            } else {
                model[modelNum].motFileNo = EVT_FILE_NONE;
                model[modelNum].mot = model[i].mot;
                model[modelNum].seq = model[i].seq;
            }
        }
        if (model[modelNum].em->check_EmPl()) {
            cPl *pl = (cPl *)model[modelNum].em;
            pl->set_eventMotionData(model[modelNum].mot, model[modelNum].seq, w->motNo, w->motLoop, w->motNum, model[modelNum].motFileNo);
            pl->evtStart();
            if (pl->clothInfoTbl) {
                for (int j = 0; j < pl->clothNum; j++)
                    PenClothReset(pl, &pl->clothInfoTbl[j]);
            }
        }
        break;
    }
    }
    model[modelNum].em->SetAlpha(cObj::ALPHA_OPAQUE);
    copyVec(model[modelNum].posOld, model[modelNum].em->pos);
    copyVec(model[modelNum].angOld, model[modelNum].em->ang);
    model[modelNum].humanFlagOld = model[modelNum].em->oba.flag;
    model[modelNum].umaOld = model[modelNum].em->uma;
    model[modelNum].em->detachParent();
    model[modelNum].em->oba.flag |= cOba::OBA_OFF;
    if (!(w->flag & EVT_WORK::FLAG_NO_PLACE)) {
        if (w->kind == EVT_WORK::PARTNER_ENEMY) {
            cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(w->partnerNo);
            pEmGroupInfo->evtEmWorkCreate_Unique_em_id(w->partnerNo);
            model[modelNum].partner = info->em;
            copyVec(model[modelNum].partnerPosOld, model[modelNum].partner->pos);
            copyVec(model[modelNum].partnerAngOld, model[modelNum].partner->ang);
            model[modelNum].em->attachParent(model[modelNum].partner, UMA_PARTS_SEAT);
            model[modelNum].partner->pos[0] = w->pos[0];
            model[modelNum].partner->pos[1] = w->pos[1];
            model[modelNum].partner->pos[2] = w->pos[2];
            model[modelNum].partner->ang[1] = w->angY;
            f32 y = GetPosY(model[modelNum].partner->pos, FLOOR_ALL);
            if (y != POS_Y_NONE)
                model[modelNum].partner->pos[1] = y;
            model[modelNum].em->pos[0] = 0.0f;
            model[modelNum].em->pos[1] = 1.5f;
            model[modelNum].em->pos[2] = 1.0f;
            model[modelNum].em->ang[1] = 0.0f;
            model[modelNum].partner->motion.setMotion(model[modelNum].partner->motionPtr, 3, NULL, 0,
                                                      model[modelNum].partner->sequencePtr, 3, 0.0f, 0.0f, model[modelNum].partner->defMotFlg | MOT_FLG_DEFAULT);
            model[modelNum].em->oba.flag |= cOba::OBA_OFF;
            capVu0AddVectorXYZ(model[modelNum].partner->pos, model[modelNum].partner->pos, pos);
            model[modelNum].partner->PartsWorldCalc();
            model[modelNum].em->PartsWorldCalc();
        } else {
            model[modelNum].em->pos[0] = w->pos[0];
            model[modelNum].em->pos[1] = w->pos[1];
            model[modelNum].em->pos[2] = w->pos[2];
            model[modelNum].em->ang[1] = w->angY;
            f32 y = GetPosY(model[modelNum].em->pos, FLOOR_ALL);
            if (y != POS_Y_NONE)
                model[modelNum].em->pos[1] = y;
            model[modelNum].em->oba.flag |= cOba::OBA_OFF;
            capVu0AddVectorXYZ(model[modelNum].em->pos, model[modelNum].em->pos, pos);
            model[modelNum].em->PartsWorldCalc();
        }
    }
    switch (w->mdlKind) {
    case EVT_MDL_PLAYER:
        model[modelNum].selfMove = 1;
        break;
    case EVT_MDL_ENEMY:
        if (model[modelNum].em->check_EmPl())
            model[modelNum].selfMove = 1;
        else
            model[modelNum].selfMove = 0;
        break;
    }
    if (!model[modelNum].selfMove) {
        model[modelNum].em->PartsWorldCalc();
        model[modelNum].em->motion.setMotion(model[modelNum].mot, w->motNo[0], NULL, 0, model[modelNum].seq, w->motNo[0], 0.0f, 0.0f,
                                             model[modelNum].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
        model[modelNum].motIdx = 0;
        switch (w->mdlKind) {
        case EVT_MDL_PLAYER:
            break;
        case EVT_MDL_ENEMY:
            if (!model[modelNum].em->check_EmPl()) {
                cEmBase *em = (cEmBase *)model[modelNum].em;
                em->em_base_seq_move(0);
                if (em->wep00Ptr) {
                    u8 motNo = w->motNo[0];
                    if (em->emType == EM_TYPE_KIBA)
                        motNo = 0;
                    em->wep00Ptr->motion.setMotion(em->wep00Ptr->motionPtr, motNo, NULL, 0,
                                                   em->wep00Ptr->sequencePtr, motNo, 0.0f, 0.0f, model[modelNum].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                }
                if (em->wep01Ptr)
                    em->wep01Ptr->motion.setMotion(em->wep01Ptr->motionPtr, w->motNo[0], NULL, 0,
                                                   em->wep01Ptr->sequencePtr, w->motNo[0], 0.0f, 0.0f, model[modelNum].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
            }
            break;
        }
    } else {
        cPl *pl = (cPl *)model[modelNum].em;
        cPlWep **wep = pl->get_pPlWep();
        pl->Hide();
        pl->Main();
        model[modelNum].em->SetAlpha(cObj::ALPHA_OPAQUE);
        for (i = 0; i < cPl::WEP_MAX; i++, wep++) {
            if (*wep) {
                (*wep)->Main();
                (*wep)->SetAlpha(cObj::ALPHA_OPAQUE);
            }
        }
    }
    model[modelNum].cmd = w->cmd;
    model[modelNum].mdlKind = w->mdlKind;
    modelNum++;
}

/* As evtObjMdlInit(), but loads the files here. */
void cEvent::evtObjMdlInitDebug(EVT_WORK *w)
{
    u32 i;

    switch (w->mdlKind) {
    case EVT_MDL_PLAYER:
        model[modelNum].em = PlCtrl.pPl;
        if (!w->motFile) {
            model[modelNum].mot = PlCtrl.pPl->motionPtr;
            model[modelNum].seq = PlCtrl.pPl->sequencePtr;
        } else {
            for (i = 0; i < modelNum; i++) {
                if (model[i].motFileNo == event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2)
                    break;
            }
            if (i == modelNum) {
                model[modelNum].motFileNo = event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2;
                model[modelNum].mot = FileReadAlloc(event_mot_index[PlCtrl.pPl->getId()] + (w->motFile - 1) * 2, cMemory::HEAP_DEFAULT, NULL);
                model[modelNum].seq = FileReadAlloc(event_mot_index[PlCtrl.pPl->getId()] + ((w->motFile - 1) * 2 + 1), cMemory::HEAP_DEFAULT, NULL);
                pkMtnALLOffsetToPhysicalAddress(model[modelNum].mot);
                if (model[modelNum].seq)
                    pkSeqOffsetToPhysicalAddress(model[modelNum].seq);
            } else {
                model[modelNum].motFileNo = EVT_FILE_NONE;
                model[modelNum].mot = model[i].mot;
                model[modelNum].seq = model[i].seq;
            }
        }
        PlCtrl.pPl->set_eventMotionData(model[modelNum].mot, model[modelNum].seq, w->motNo, w->motLoop, w->motNum, model[modelNum].motFileNo);
        PlCtrl.pPl->evtStart();
        break;
    case EVT_MDL_ENEMY: {
        cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(w->no);
        pEmGroupInfo->evtEmWorkCreate_Unique_em_id(w->no);
        model[modelNum].em = info->em;
        if (!w->motFile) {
            model[modelNum].mot = info->em->motionPtr;
            model[modelNum].seq = info->em->sequencePtr;
        } else {
            u32 id = info->em->getId();
            id = id >= EM_ID_PL_TOP ? id - EM_ID_PL_TOP : id;
            for (i = 0; i < modelNum; i++) {
                if (model[i].motFileNo == event_mot_index[id] + (w->motFile - 1) * 2)
                    break;
            }
            if (i == modelNum) {
                model[i].motFileNo = event_mot_index[id] + (w->motFile - 1) * 2;
                model[modelNum].mot = FileReadAlloc(model[modelNum].motFileNo, cMemory::HEAP_DEFAULT, NULL);
                model[modelNum].seq = FileReadAlloc(model[modelNum].motFileNo + 1, cMemory::HEAP_DEFAULT, NULL);
                pkMtnALLOffsetToPhysicalAddress(model[modelNum].mot);
                if (model[modelNum].seq)
                    pkSeqOffsetToPhysicalAddress(model[modelNum].seq);
            } else {
                model[modelNum].motFileNo = EVT_FILE_NONE;
                model[modelNum].mot = model[i].mot;
                model[modelNum].seq = model[i].seq;
            }
        }
        if (model[modelNum].em->check_EmPl()) {
            cPl *pl = (cPl *)model[modelNum].em;
            pl->set_eventMotionData(model[modelNum].mot, model[modelNum].seq, w->motNo, w->motLoop, w->motNum, model[modelNum].motFileNo);
            pl->evtStart();
            if (pl->clothInfoTbl) {
                for (int j = 0; j < pl->clothNum; j++)
                    PenClothReset(pl, &pl->clothInfoTbl[j]);
            }
        }
        break;
    }
    }
    copyVec(model[modelNum].posOld, model[modelNum].em->pos);
    copyVec(model[modelNum].angOld, model[modelNum].em->ang);
    model[modelNum].humanFlagOld = model[modelNum].em->oba.flag;
    model[modelNum].umaOld = model[modelNum].em->uma;
    model[modelNum].em->detachParent();
    model[modelNum].em->SetAlpha(cObj::ALPHA_OPAQUE);
    model[modelNum].em->oba.flag |= cOba::OBA_OFF;
    if (!(w->flag & EVT_WORK::FLAG_NO_PLACE)) {
        if (w->kind == EVT_WORK::PARTNER_ENEMY) {
            cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(w->partnerNo);
            pEmGroupInfo->evtEmWorkCreate_Unique_em_id(w->partnerNo);
            model[modelNum].partner = info->em;
            copyVec(model[modelNum].partnerPosOld, model[modelNum].partner->pos);
            copyVec(model[modelNum].partnerAngOld, model[modelNum].partner->ang);
            model[modelNum].em->attachParent(model[modelNum].partner, UMA_PARTS_SEAT);
            model[modelNum].partner->pos[0] = w->pos[0];
            model[modelNum].partner->pos[1] = w->pos[1];
            model[modelNum].partner->pos[2] = w->pos[2];
            model[modelNum].partner->ang[1] = w->angY;
            f32 y = GetPosY(model[modelNum].partner->pos, FLOOR_ALL);
            if (y != POS_Y_NONE)
                model[modelNum].partner->pos[1] = y;
            model[modelNum].em->pos[0] = 0.0f;
            model[modelNum].em->pos[1] = 1.5f;
            model[modelNum].em->pos[2] = 1.0f;
            model[modelNum].em->ang[1] = 0.0f;
            model[modelNum].partner->motion.setMotion(model[modelNum].partner->motionPtr, 3, NULL, 0,
                                                      model[modelNum].partner->sequencePtr, 3, 0.0f, 0.0f, model[modelNum].partner->defMotFlg | MOT_FLG_DEFAULT);
            model[modelNum].em->oba.flag |= cOba::OBA_OFF;
            capVu0AddVectorXYZ(model[modelNum].partner->pos, model[modelNum].partner->pos, pos);
            model[modelNum].em->PartsWorldCalc();
            model[modelNum].partner->PartsWorldCalc();
        } else {
            model[modelNum].em->pos[0] = w->pos[0];
            model[modelNum].em->pos[1] = w->pos[1];
            model[modelNum].em->pos[2] = w->pos[2];
            model[modelNum].em->ang[1] = w->angY;
            f32 y = GetPosY(model[modelNum].em->pos, FLOOR_ALL);
            if (y != POS_Y_NONE)
                model[modelNum].em->pos[1] = y;
            model[modelNum].em->oba.flag |= cOba::OBA_OFF;
            capVu0AddVectorXYZ(model[modelNum].em->pos, model[modelNum].em->pos, pos);
            model[modelNum].em->PartsWorldCalc();
        }
    }
    switch (w->mdlKind) {
    case EVT_MDL_PLAYER:
        model[modelNum].selfMove = 1;
        break;
    case EVT_MDL_ENEMY:
        if (model[modelNum].em->check_EmPl())
            model[modelNum].selfMove = 1;
        else
            model[modelNum].selfMove = 0;
        break;
    }
    if (!model[modelNum].selfMove) {
        model[modelNum].em->PartsWorldCalc();
        model[modelNum].em->motion.setMotion(model[modelNum].mot, w->motNo[0], NULL, 0, model[modelNum].seq, w->motNo[0], 0.0f, 0.0f,
                                             model[modelNum].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
        model[modelNum].motIdx = 0;
        switch (w->mdlKind) {
        case EVT_MDL_PLAYER:
            break;
        case EVT_MDL_ENEMY:
            if (!model[modelNum].em->check_EmPl()) {
                cEmBase *em = (cEmBase *)model[modelNum].em;
                em->em_base_seq_move(0);
                if (em->wep00Ptr) {
                    u8 motNo = w->motNo[0];
                    if (em->emType == EM_TYPE_KIBA)
                        motNo = 0;
                    em->wep00Ptr->motion.setMotion(em->wep00Ptr->motionPtr, motNo, NULL, 0,
                                                   em->wep00Ptr->sequencePtr, motNo, 0.0f, 0.0f, model[modelNum].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                }
                if (em->wep01Ptr)
                    em->wep01Ptr->motion.setMotion(em->wep01Ptr->motionPtr, w->motNo[0], NULL, 0,
                                                   em->wep01Ptr->sequencePtr, w->motNo[0], 0.0f, 0.0f, model[modelNum].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
            }
            break;
        }
    } else {
        cPl *pl = (cPl *)model[modelNum].em;
        cPlWep **wep = pl->get_pPlWep();
        pl->Main();
        model[modelNum].em->SetAlpha(cObj::ALPHA_OPAQUE);
        for (i = 0; i < cPl::WEP_MAX; i++, wep++) {
            if (*wep) {
                (*wep)->Main();
                (*wep)->SetAlpha(cObj::ALPHA_OPAQUE);
            }
        }
    }
    model[modelNum].cmd = w->cmd;
    model[modelNum].mdlKind = w->mdlKind;
    modelNum++;
}

/* Adds a scenery model to the cutscene. */
void cEvent::evtScrMdlInit(EVT_WORK *w)
{
    if (!pScrSetWork->mdl[w->no]) {
        playing = 0;
        return;
    }
    model[modelNum].scrMdl = (cScrSetMdlWait *)pScrSetWork->mdl[w->no];
    if (!(model[modelNum].scrMdl->flag & cScrSetMdl::FLAG_JOINTS)) {
        playing = 0;
        return;
    }
    model[modelNum].mot = model[modelNum].scrMdl->motionPtr;
    if (!model[modelNum].mot) {
        playing = 0;
        return;
    }
    model[modelNum].seq = model[modelNum].scrMdl->sequencePtr;
    model[modelNum].scrMdl->forcedHide = 0;
    model[modelNum].scrMdl->motion.setMotion(model[modelNum].mot, w->motNo[0], NULL, 0, model[modelNum].seq, w->motNo[0], 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
    model[modelNum].motIdx = 0;
    model[modelNum].scrMdl->motion.moveMotion();
    cParts *parts = model[modelNum].scrMdl->child;
    for (int i = 0; i < model[modelNum].scrMdl->numParts; i++) {
        copyMtx(parts->get_oldLMat(), parts->getLMat2());
        parts = parts->child;
    }
    model[modelNum].scrMdl->PartsWorldCalc();
    model[modelNum].motSet = 0;
    model[modelNum].cmd = w->cmd;
    model[modelNum].mdlKind = w->mdlKind;
    modelNum++;
}

/* Runs one frame of the cutscene; nothing moves when move is 0. Returns 1 when it has finished. */
int cEvent::evtMove(u32 move)
{
    u32 num;
    u32 no;
    u32 *sound;

    if (Flg_ck(Sys.stopFlag, STOP_EVENT))
        move = 0;
    if (playing != 1)
        return 0;
    switch (moveState) {
    case MOVE_INIT: { /* starts to load the music; without a sound file the cutscene starts at once */
        evtStartLight(PlCtrl.pPl->getId());
        streamWait = 0;
        if (file[0].sound) {
            sound = file[0].sound + 1;
            for (u32 i = 0; i < 3; i++) {
                num = *sound++;
                for (u32 j = 0; j < num; j++)
                    sound++;
            }
            num = *sound;
            no = sound[1];
            if (num) {
                channel = cADX::CHANNEL_NUM;
                channel = Adx.changeStream(cADX::PURPOSE_EVENT, no + cADX::STREAM_EVENT, 30, 0, cADX::FLAG_PAUSE, 100, 100.0f, 0.0f);
            } else {
                channel = cADX::CHANNEL_NONE;
            }
            moveState++;
        } else {
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(40.0f);
            if (!Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) && !Flg_ck(Sys.debugFlag, DBG_TXT_EMSET))
                setEvtMot();
            if (cameraNo != CAMERA_NONE)
                evtCamCallAtPos(cameraNo, pos);
            moveState = MOVE_PLAY;
        }
        break;
    }
    case MOVE_WAIT_STREAM: { /* until the music is ready; then motions, vibration and effects start */
        if (channel != cADX::CHANNEL_NONE) {
            streamWait++;
            if (streamWait <= STREAM_WAIT_MAX) {
                if (Adx.getStreamStatus(channel) != cADX::STATUS_PAUSE)
                    return 0;
                Adx.pauseStream(channel, 0);
            }
        }
        if (Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) || Flg_ck(Sys.debugFlag, DBG_TXT_EMSET))
            setEvtMotDebug();
        else
            setEvtMot();
        if (file[0].vib)
            Vib.setVibData(file[0].vib);
        /* the effects: for all stages, for all but Saihokutan, only for Saihokutan */
        sound = file[0].sound;
        sound++;
        for (u32 i = 0; i < 3; i++) {
            num = *sound++;
            for (u32 j = 0; j < num; j++, sound++) {
                no = *sound;
                switch (i) {
                case 0:
                    effect_sys.emi_set(no, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_EVENT, cEFF_SYSTEM::EMI_SET_EVENT_MDL, 2);
                    break;
                case 1:
                    if (Game.roomNo != STAGE_SAIHOKUTAN)
                        effect_sys.emi_set(no, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_EVENT, cEFF_SYSTEM::EMI_SET_EVENT_MDL, 2);
                    break;
                case 2:
                    if (Game.roomNo == STAGE_SAIHOKUTAN)
                        effect_sys.emi_set(no, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_EVENT, cEFF_SYSTEM::EMI_SET_EVENT_MDL, 2);
                    break;
                }
            }
        }
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(40.0f);
        if (cameraNo != CAMERA_NONE)
            evtCamCallAtPos(cameraNo, pos);
        moveState++;
    }
        /* fall through */
    case MOVE_PLAY: /* runs the commands, then checks for the end */
        if (!ending) {
            u32 modelNo = 0;
            VEC lightPos;
            VEC lightCol;
            for (EVT_WORK *w = work; w->cmd != EVT_CMD_END; w++) {
                if (move == 1 && w->startFrame == frame) {
                    switch (w->cmd) {
                    case EVT_CMD_MDL:
                    case EVT_CMD_SCR_MDL:
                    case EVT_CMD_2:
                        break;
                    case EVT_CMD_MSG:
                        Game.get_pRoom()->get_pCockpit()->sendMsg(w->msgNo, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                        break;
                    case EVT_CMD_FLAG_ON:
                        Flg_on(Sys.roomFlag, w->partnerNo);
                        break;
                    case EVT_CMD_FLAG_OFF:
                        Flg_off(Sys.roomFlag, w->partnerNo);
                        break;
                    case EVT_CMD_SCR_SHOW:
                        pScrSetWork->mdl[w->no]->forcedHide = 0;
                        break;
                    case EVT_CMD_SCR_HIDE:
                        pScrSetWork->mdl[w->no]->forcedHide = 1;
                        break;
                    case EVT_CMD_COCKPIT:
                        if (!Flg_ck(Sys.sysFlag, SYS_E3_MODE)) {
                            Game.get_pRoom()->get_pCockpit()->get_Event()->setEvent();
                            cockpitOn = 1;
                        }
                        break;
                    case EVT_CMD_DOOR:
                        if (w->kind < 24)
                            SndSE.seReq2D(EmCtrl.seBankNo, SE_DOOR, 0);
                        if (!Flg_ck(Sys.sysFlag, SYS_E3_MODE))
                            Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEventON();
                        break;
                    case EVT_CMD_END:
                        break;
                    }
                }
                if (w->startFrame <= frame) {
                    switch (w->cmd) {
                    case EVT_CMD_MDL:
                        evtMdlMove(w, modelNo, move);
                        modelNo++;
                        break;
                    case EVT_CMD_SCR_MDL:
                        evtScrMdlMove(w, modelNo, move);
                        modelNo++;
                        break;
                    }
                } else {
                    switch (w->cmd) {
                    case EVT_CMD_MDL:
                        modelNo++;
                        break;
                    case EVT_CMD_SCR_MDL:
                        model[modelNo].scrMdl->PartsWorldCalc();
                        modelNo++;
                        break;
                    }
                }
            }
            if (!Flg_ck(Sys.debugFlag, DBG_SHIMAMORI_MACHINE) && move == 1)
                frame++;
            lightCol[0] = 0.1f;
            lightCol[1] = 0.1f;
            lightCol[2] = 0.1f;
            lightCol[3] = 0.1f;
            setLightPos(lightPos, CamWork.get_pos());
            WorldLight.SetPointLight(1, lightPos, 80.0f, lightCol, 8.0f);
        }
        if (cameraNo == CAMERA_91D && frame == 190)
            effect_sys.eff_del(EFF_R010_START, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        if (cameraNo == CAMERA_744 && frame == 780) {
            if (Game.roomNo == STAGE_HONNOUJI_A)
                effect_sys.eff_del(EFF_HONNOUJI_A, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            if (Game.roomNo == STAGE_SAIHOKUTAN) {
                effect_sys.eff_del(EFF_R001_FOG, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFF_R001_FOG_PAR, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFF_R001_SNOW_PAR, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFF_R001_STORM, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFF_R001_STORM_PAR, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            }
        }
        switch (endState) {
        case 0: /* until 20 frames before the end, or until the player skips it */
            if (endFrame == frame + 20 ||
                (!Flg_ck(Sys.debugFlag, DBG_TXT_EMSET) && PadCheck.checkPad(cPadCheck::BUTTON_SKIP, cPadCheck::TIMING_PUSH))) {
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(20.0f);
                endState++;
            }
            endCnt = 0;
            break;
        case 1: /* until the screen is black */
            endCnt++;
            if (endCnt >= 25)
                endState++;
            break;
        case 2: /* the commands stop */
            ending = 1;
            endState++;
            break;
        case 3: /* restores the battle */
            evtExit();
            endState++;
            if (cameraNo == CAMERA_91D)
                effect_sys.eff_del(EFF_R010_START, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            /* fall through */
        case 4: /* until the cockpit is ready */
            if (Game.get_pRoom()->get_pCockpit()->isALLEventInitOK() != 1)
                return 0;
            if (cinemaTex) {
                Memory.freeHeap(cinemaTex, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 2665);
                cinemaTex = NULL;
            }
            Flg_off(Sys.sysFlag, SYS_MOT_EVENT);
            playing = 0;
            endState = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* One frame of a model in a cutscene; w: its line in the file, no: its index in model, move: 0 = the game is paused.
   Each motion of w->motNo is played motLoop times. Always returns 0. */
int cEvent::evtMdlMove(EVT_WORK *w, u32 no, u32 move)
{
    int show = 1;
    VEC nullMove;
    VEC nullTurn;

    /* From here on the model is hidden, but it still moves. */
    if (w->time > 0 && w->time + w->startFrame < frame)
        model[no].em->Hide();
    if (show == 1) {
        if (model[no].partner) {
            model[no].partner->motion.moveMotion();
            model[no].partner->motion.getNullMove(nullMove, nullTurn, false);
            model[no].partner->motion.addNullMove(nullMove, nullTurn);
            f32 y = GetPosY(model[no].partner->pos, FLOOR_ALL);
            if (y != POS_Y_NONE)
                model[no].partner->pos[1] = y;
            ((cEmBase *)model[no].partner)->em_base_seq_move(1);
            model[no].partner->PartsWorldCalc();
            EmCtrl.emArrayPushBack(model[no].partner);
        }
        if (model[no].selfMove) {
            cPl *pl = (cPl *)model[no].em;
            pl->hide = 0;
            pl->hideOld = 0;
            if (move == 1)
                pl->Main();
            else
                pl->PauseProcessing();
            model[no].em->SetAlpha(cObj::ALPHA_OPAQUE);
            if (model[no].em->isShow())
                EmCtrl.emArrayPushBack(model[no].em);
            cPlWep **wep = pl->get_pPlWep();
            for (u32 i = 0; i < cPl::WEP_MAX; i++) {
                if (wep[i]) {
                    if (move == 1) {
                        wep[i]->Main();
                        wep[i]->SetAlpha(cObj::ALPHA_OPAQUE);
                    } else {
                        wep[i]->PauseProcessing();
                    }
                    if (wep[i]->isShow() && model[no].em->isShow())
                        EmCtrl.emArrayPushBack(wep[i]);
                }
            }
        } else {
            if (move == 1) {
                if (model[no].em->motion.moveMotion()) {
                    model[no].loopCnt++;
                    if (model[no].loopCnt >= w->motLoop[model[no].motIdx]) {
                        model[no].loopCnt = 0;
                        model[no].motIdx++;
                        if (model[no].motIdx < w->motNum) {
                            model[no].em->motion.setMotion(model[no].mot, w->motNo[model[no].motIdx], NULL, 0,
                                                           model[no].seq, w->motNo[model[no].motIdx], 0.0f, 0.0f, model[no].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                            switch (w->mdlKind) {
                            case EVT_MDL_PLAYER:
                                break;
                            case EVT_MDL_ENEMY:
                                if (!model[no].em->check_EmPl()) {
                                    cEmBase *em = (cEmBase *)model[no].em;
                                    em->em_base_seq_move(1);
                                    if (em->wep00Ptr)
                                        em->wep00Ptr->motion.setMotion(em->wep00Ptr->motionPtr, w->motNo[model[no].motIdx], NULL, 0,
                                                                       em->wep00Ptr->sequencePtr, w->motNo[model[no].motIdx], 0.0f, 0.0f,
                                                                       model[no].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                                    if (em->wep01Ptr)
                                        em->wep01Ptr->motion.setMotion(em->wep01Ptr->motionPtr, w->motNo[model[no].motIdx], NULL, 0,
                                                                       em->wep01Ptr->sequencePtr, w->motNo[model[no].motIdx], 0.0f, 0.0f,
                                                                       model[no].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                                }
                                break;
                            }
                        }
                    } else if (model[no].motIdx < w->motNum) {
                        model[no].em->motion.setMotion(model[no].mot, w->motNo[model[no].motIdx], NULL, 0,
                                                       model[no].seq, w->motNo[model[no].motIdx], 0.0f, 0.0f, model[no].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                        switch (w->mdlKind) {
                        case EVT_MDL_PLAYER:
                            break;
                        case EVT_MDL_ENEMY:
                            if (!model[no].em->check_EmPl()) {
                                cEmBase *em = (cEmBase *)model[no].em;
                                if (em->wep00Ptr)
                                    em->wep00Ptr->motion.setMotion(em->wep00Ptr->motionPtr, w->motNo[model[no].motIdx], NULL, 0,
                                                                   em->wep00Ptr->sequencePtr, w->motNo[model[no].motIdx], 0.0f, 0.0f,
                                                                   model[no].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                                if (em->wep01Ptr)
                                    em->wep01Ptr->motion.setMotion(em->wep01Ptr->motionPtr, w->motNo[model[no].motIdx], NULL, 0,
                                                                   em->wep01Ptr->sequencePtr, w->motNo[model[no].motIdx], 0.0f, 0.0f,
                                                                   model[no].em->defMotFlg | _Motion::FLAG_ROOT_MOVE);
                            }
                            break;
                        }
                    }
                }
                if (!model[no].em->check_EmPl())
                    ((cEmBase *)model[no].em)->em_base_seq_move(1);
                model[no].em->motion.getNullMove(nullMove, nullTurn, false);
                model[no].em->motion.addNullMove(nullMove, nullTurn);
                f32 y = GetPosY(model[no].em->pos, FLOOR_ALL);
                if (y != POS_Y_NONE)
                    model[no].em->pos[1] = y;
                model[no].em->kageY = model[no].em->pos[1];
                model[no].em->PartsWorldCalc();
                if (model[no].em->clothInfoTbl) {
                    for (int i = 0; i < model[no].em->clothNum; i++)
                        PenClothMove3(model[no].em, &model[no].em->clothInfoTbl[i], i);
                }
            } else {
                model[no].em->PauseProcessing();
            }
            model[no].em->hide = 0;
            model[no].em->hideOld = model[no].em->hide;
            model[no].em->SetAlpha(cObj::ALPHA_OPAQUE);
            if (model[no].em->isShow())
                EmCtrl.emArrayPushBack(model[no].em);
            if (w->mdlKind == EVT_MDL_ENEMY && !model[no].em->check_EmPl()) {
                cEmBase *em = (cEmBase *)model[no].em;
                cEnemy *wep = em->wep00Ptr;
                if (wep) {
                    wep->SetAlpha(cObj::ALPHA_OPAQUE);
                    if (move == 1) {
                        wep->motion.moveMotion();
                        wep->PartsWorldCalc();
                    } else {
                        wep->PauseProcessing();
                    }
                    if (em->wep00Ptr->isShow())
                        EmCtrl.emArrayPushBack(em->wep00Ptr);
                }
                wep = em->wep01Ptr;
                if (wep) {
                    wep->SetAlpha(cObj::ALPHA_OPAQUE);
                    if (move == 1) {
                        wep->motion.moveMotion();
                        wep->PartsWorldCalc();
                    } else {
                        wep->PauseProcessing();
                    }
                    if (em->wep01Ptr->isShow())
                        EmCtrl.emArrayPushBack(em->wep01Ptr);
                }
            }
        }
    } else {
        model[no].em->kageDispSet(0); /* never: show is always 1 */
    }
    return 0;
}

/* One frame of a scenery model: plays its motions one after the other. */
int cEvent::evtScrMdlMove(EVT_WORK *w, u32 no, u32 move)
{
    if (move == 1) {
        switch (model[no].motSet) {
        case 0: /* starts the next motion */
            model[no].scrMdl->motion.setMotion(model[no].mot, w->motNo[model[no].motIdx], NULL, 0, model[no].seq, w->motNo[model[no].motIdx], 0.0f, 0.0f, 0);
            model[no].motSet++;
            /* fall through */
        case 1: /* until it ends */
            if (model[no].scrMdl->motion.moveMotion()) {
                model[no].motIdx++;
                if (model[no].motIdx < w->motNum)
                    model[no].motSet = 0;
            }
            break;
        }
        model[no].scrMdl->PartsWorldCalc();
    } else {
        model[no].scrMdl->PauseProcessing();
    }
    model[no].scrMdl->SetAlpha(cObj::ALPHA_OPAQUE);
    return 0;
}

/* Restores everything to its state before the cutscene. */
void cEvent::evtExit()
{
    EVT_WORK *w = work;
    u32 i;
    u32 no = 0;

    if (playing == 1) {
        if (Flg_ck(Sys.debugFlag, DBG_TXT_EMSET) || Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL))
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(1.0f);
        for (; w->cmd != EVT_CMD_END; w++) {
            switch (w->cmd) {
            case EVT_CMD_MDL:
                if (model[no].partner) {
                    model[no].em->detachParent();
                    copyVec(model[no].partner->pos, model[no].partnerPosOld);
                    copyVec(model[no].partner->ang, model[no].partnerAngOld);
                    model[no].em->evtReturn();
                    f32 y = GetPosY(model[no].partner->pos, FLOOR_ALL);
                    if (y != POS_Y_NONE)
                        model[no].partner->pos[1] = y;
                    model[no].partner->PartsInit();
                }
                model[no].em->kageDispSet(1);
                model[no].em->evtReturn();
                copyVec(model[no].em->pos, model[no].posOld);
                copyVec(model[no].em->ang, model[no].angOld);
                model[no].em->oba.flag = model[no].humanFlagOld;
                model[no].em->uma = model[no].umaOld;
                if (model[no].em->uma)
                    model[no].em->attachParent(model[no].em->uma, UMA_PARTS_SEAT);
                {
                    f32 y = GetPosY(model[no].em->pos, FLOOR_ALL);
                    if (y != POS_Y_NONE)
                        model[no].em->pos[1] = y;
                }
                model[no].em->PartsInit();
                switch (w->mdlKind) {
                case EVT_MDL_PLAYER:
                    model[no].em->rno0 = PL_RNO0_MOVE;
                    {
                        cPl *pl = (cPl *)model[no].em;
                        pl->setDmCnt(60);
                        pl->plEventFlagOn();
                    }
                    break;
                case EVT_MDL_ENEMY:
                    pEmGroupInfo->evtEmWorkReset_Unique_em_id(w->no);
                    break;
                }
                if (w->motFile) {
                    if (model[no].mot) {
                        if (model[no].motFileNo != EVT_FILE_NONE)
                            Memory.freeHeap(model[no].mot, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 3304);
                    }
                    if (model[no].seq) {
                        if (model[no].motFileNo != EVT_FILE_NONE)
                            Memory.freeHeap(model[no].seq, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 3309);
                    }
                }
                no++;
                break;
            case EVT_CMD_SCR_MDL:
                model[no].scrMdl->forcedHide = 1;
                no++;
                break;
            }
        }
    }
    if (!Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) && !Flg_ck(Sys.debugFlag, DBG_TXT_EMSET)) {
        if (useCockpit == 1) {
            if (evtCockpitCinemaScope(cockpitType) == 1)
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvOFF();
        } else if (useCinemaScope == 1) {
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvOFF();
        }
    }
    Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEnd_ALL();
    if (useCockpit == 1) {
        grPartsManager->RetBGEvent();
        Game.get_pRoom()->get_pCockpit()->get_Event()->endEvent();
        if (cockpitType == EVENT_PLAYER_LOSE || cockpitType == EVENT_BOSS_APPEAR) {
            effect_sys.eff_disp(1, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
            for (i = cSetEff::EFF_KIND_BLOCK; (int)i < cEFF_SYSTEM::EFF_KIND_ROOM; i++)
                effect_sys.eff_disp(1, cEFF_SYSTEM::EFF_NONE, i, NULL, NULL);
        }
    }
    cockpitOn = 0;
    if (useDoor == 1)
        Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEventOFF();
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_EVENT, NULL, NULL, 0);
    cSEF.clrSetEff();
    if (channel != cADX::CHANNEL_NONE) {
        if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) == channel)
            Adx.fadeSetStream(channel, cADX::FADE_OUT, 60, -1.0f);
    }
    useCockpit = 0;
    useDoor = 0;
    for (i = 0; i < MODEL_MAX; i++) {
        model[i].motIdx = 0;
        model[i].loopCnt = 1;
        model[i].em = NULL;
        model[i].scrMdl = NULL;
        model[i].mot = NULL;
        model[i].seq = NULL;
    }
    modelNum = 0;
    if (file[0].list) {
        Memory.freeHeap(file[0].list, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 3423);
        file[0].list = NULL;
    }
    if (file[0].sound) {
        Memory.freeHeap(file[0].sound, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 3427);
        file[0].sound = NULL;
    }
    if (file[0].vib) {
        Memory.freeHeap(file[0].vib, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 3431);
        file[0].vib = NULL;
    }
    evtCamFree();
    PlCtrl.pPl->Show();
    evtEndLight(PlCtrl.pPl->getId());
    g_rScr->clipGame = 1;
    g_rScr->SetClipDistGame();
    Vib.setVibStop();
    pEmGroupInfo->gameStart = 1;
}

/* The model no of the cutscene; partsNo: 0 = the model itself, otherwise one of its weapons. */
cObj *cEvent::getEvtMdlPtrEff(u32 no, u32 partsNo)
{
    if (no >= modelNum || model[no].cmd != EVT_CMD_MDL)
        return NULL;
    if (partsNo == 0)
        return model[no].em;
    switch (model[no].mdlKind) {
    case EVT_MDL_PLAYER:
        if (partsNo < 1 || partsNo > cPl::WEP_MAX)
            return NULL;
        return ((cPl *)model[no].em)->get_pPlWep()[partsNo - 1];
    case EVT_MDL_ENEMY:
        if (model[no].em->check_EmPl()) {
            if (partsNo < 1 || partsNo > cPl::WEP_MAX)
                return NULL;
            return ((cPl *)model[no].em)->get_pPlWep()[partsNo - 1];
        } else {
            cEmBase *em = (cEmBase *)model[no].em;
            switch (partsNo) {
            case 1:
                return em->wep00Ptr;
            case 2:
                return em->wep01Ptr;
            }
        }
        break;
    }
    return NULL;
}

cScrSetMdlWait *cEvent::getEvtScrMdlPtrEff(u32 no)
{
    if (no >= modelNum || model[no].cmd != EVT_CMD_SCR_MDL)
        return NULL;
    return model[no].scrMdl;
}

int cEvent::Initialize()
{
    u32 i;

    fileNum = 0;
    for (i = 0; i < FILE_MAX; i++) {
        file[i].no = EVT_FILE_NONE;
        file[i].list = NULL;
    }
    camFileNum = 0;
    for (i = 0; i < FILE_MAX; i++) {
        camFile[i].no = EVT_FILE_NONE;
        camFile[i].data = NULL;
    }
}

void cEvent::Release()
{
    fileNum = 0;
    camFileNum = 0;
}

void cEvent::pkmFree()
{
}

/* Whether the screen shows the image of a defeated player or of a boss that appears. */
int cEvent::plEventCk()
{
    if (!Flg_ck(Sys.sysFlag, SYS_MOT_EVENT))
        return 0;
    if (useCockpit == 1 && (cockpitType == EVENT_PLAYER_LOSE || cockpitType == EVENT_BOSS_APPEAR))
        return 1;
    return 0;
}

/* Restores the light from before the cutscene, except for the character chrNo. */
void cEvent::evtEndLight(int chrNo)
{
    WorldLight.SetFogCol(fogR, fogG, fogB, 1);
    WorldLight.SetAmbScr(ambScr, 1);
    for (int i = 0; i < LIGHT_CHR_NUM; i++) {
        if (i != chrNo)
            WorldLight.SetAmbChr(ambChr, i, 1);
    }
}

void cEvent::evtStartLight(int chrNo)
{
    VEC amb;
    u8 r;
    u8 g;
    u8 b;

    WorldLight.GetFogNow(&fogR, &fogG, &fogB);
    WorldLight.GetAmbScrNow(ambScr);
    WorldLight.GetAmbChrNow(ambChr, chrNo);
    WorldLight.GetInitFog(&r, &g, &b);
    WorldLight.SetFogCol(r, g, b, 1);
    WorldLight.GetInitAmbScr(amb);
    WorldLight.SetAmbScr(amb, 1);
    WorldLight.GetInitAmbChr(amb);
    for (int i = 0; i < LIGHT_CHR_NUM; i++) {
        if (i != chrNo)
            WorldLight.SetAmbChr(amb, i, 1);
    }
}

void cEvent::setEvtMot()
{
    PlCtrl.pPl->Hide();
    pEmGroupInfo->allGameWaitDel();
    modelNum = 0;
    for (EVT_WORK *w = work; w->cmd != EVT_CMD_END; w++) {
        switch (w->cmd) {
        case EVT_CMD_MDL:
            evtObjMdlInit(w);
            break;
        case EVT_CMD_SCR_MDL:
            evtScrMdlInit(w);
            break;
        case EVT_CMD_2:
        case EVT_CMD_MSG:
        case EVT_CMD_FLAG_ON:
        case EVT_CMD_FLAG_OFF:
        case EVT_CMD_SCR_SHOW:
        case EVT_CMD_SCR_HIDE:
        case EVT_CMD_COCKPIT:
        case EVT_CMD_DOOR:
        case EVT_CMD_END:
            break;
        }
    }
    if (useCockpit == 1)
        grPartsManager->PrepareBGEvent();
    int isBarOn = 0;
    if (useCockpit == 1) {
        isBarOn = evtCockpitCinemaScope(cockpitType);
        if (isBarOn == 1)
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvON();
    } else if (useCinemaScope == 1) {
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvON();
    } else {
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeON();
    }
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_HIT, NULL, NULL, 0);
    Flg_on(Sys.sysFlag, SYS_MOT_EVENT);
    if (plEventCk()) {
        effect_sys.eff_disp(0, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        for (int i = cSetEff::EFF_KIND_BLOCK; i < cEFF_SYSTEM::EFF_KIND_ROOM; i++)
            effect_sys.eff_disp(0, cEFF_SYSTEM::EFF_NONE, i, NULL, NULL);
    }
    g_rScr->SetClipDistEvent();
}

/* As setEvtMot(), without loading anything before; it waits for the files. */
void cEvent::setEvtMotDebug()
{
    modelNum = 0;
    for (EVT_WORK *w = work; w->cmd != EVT_CMD_END; w++) {
        switch (w->cmd) {
        case EVT_CMD_MDL:
            evtObjMdlInitDebug(w);
            break;
        case EVT_CMD_SCR_MDL:
            evtScrMdlInit(w);
            break;
        case EVT_CMD_2:
        case EVT_CMD_MSG:
        case EVT_CMD_FLAG_ON:
        case EVT_CMD_FLAG_OFF:
        case EVT_CMD_SCR_SHOW:
        case EVT_CMD_SCR_HIDE:
            break;
        case EVT_CMD_COCKPIT:
            if (w->kind)
                Game.get_pRoom()->get_pCockpit()->get_Event()->initEvent((EventType)(w->kind - 1), w->no);
            else
                Game.get_pRoom()->get_pCockpit()->get_Event()->initEvent(EVENT_BOSS_APPEAR, w->no);
            while (!Game.get_pRoom()->get_pCockpit()->get_Event()->isEndInit())
                Game.get_pRoom()->get_pCockpit()->main();
            if (!Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) && !Flg_ck(Sys.debugFlag, DBG_TXT_EMSET)) {
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv_init(w->no);
                while (!Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv_isEndInit())
                    Game.get_pRoom()->get_pCockpit()->main();
                Game.get_pRoom()->get_pCockpit()->main();
            }
            useCockpit = 1;
            break;
        case EVT_CMD_DOOR:
            Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEvent_init(w->kind, (DoorEventType)door_evt_type[w->kind]);
            while (!Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEvent_isEndInit())
                Game.get_pRoom()->get_pCockpit()->main();
            Game.get_pRoom()->get_pCockpit()->main();
            useDoor = 1;
            break;
        case EVT_CMD_END:
            break;
        }
    }
    if (useCockpit == 1)
        grPartsManager->PrepareBGEvent();
    if (!Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) && !Flg_ck(Sys.debugFlag, DBG_TXT_EMSET)) {
        if (useCockpit == 1) {
            if (evtCockpitCinemaScope(cockpitType) == 1)
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvON();
        } else {
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeON();
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv2_init(Scenario->getStageCSTex(), FILE_CINEMA_TEX);
        }
    }
    Flg_on(Sys.sysFlag, SYS_MOT_EVENT);
}
