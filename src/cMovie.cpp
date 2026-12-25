/* Plays the movies. */
#include "cMovie.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cMemory.h"
#include "eekernel.h"
#include "global.h"
#include "libc.h"
#include "libgraph.h"
#include "libgs.h"

#define SOURCE_FILE "D:/muhon/prog/cMovie.cpp"
#define NO_PLAYER ((MWPLY)0xFFFFFFFF)
#define NO_FRAME 0xFFFFFFFF

enum
{
    MOVIE_WIDTH = 512,
    MOVIE_HEIGHT = 448, /* on the whole display each image is only one field of it */
    MOVIE_BPS_MAX = 0x800000
};

cMovie Movie;

cMovie::cMovie()
{
    player = NO_PLAYER;
    stopping = 0;
    requested = 0;
    poly = NULL;
}

cMovie::~cMovie()
{
}

void cMovie::init()
{
    MwsfdInitPrm prm;

    memset(&prm, 0, sizeof(prm));
    prm.vhz = 59.94f;
    prm.disp_cycle = 1;
    prm.disp_latency = 0;
    prm.dec_svr = 0;
    mwPlyInitSfdFx(&prm);
    frameNo = NO_FRAME;
    totalFrameNum = NO_FRAME;
}

void cMovie::playFullScreenMovie()
{
    MwsfdCrePrm prm;
    u32 fileNo = reqFileNo;

    flag = reqFlag;
    Memory.resetUserHeap(cMemory::HEAP_MOVIE, 0);
    memset(&prm, 0, sizeof(prm));
    prm.ftype = 1;
    prm.max_bps = MOVIE_BPS_MAX;
    prm.max_width = MOVIE_WIDTH;
    prm.max_height = MOVIE_HEIGHT / 2;
    prm.nfrm_pool_wk = 2;
    prm.max_stm = 1;
    prm.compo_mode = 0;
    prm.wksize = mwPlyCalcWorkCprmSfd(&prm);
    prm.work = Memory.allocHeap(prm.wksize, cMemory::HEAP_MOVIE, 0, 0x80, SOURCE_FILE, 199);
    player = mwPlyCreateSofdec(&prm);
    if (flag & FLAG_LOOP)
        mwPlyStartAfsLp(player, cADX::AFS_LINK_DATA_01, fileNo);
    else
        mwPlyStartAfs(player, cADX::AFS_LINK_DATA_01, fileNo);
    playerStatus = mwPlyGetStat(player);
    oldPlayerStatus = MWE_PLY_STAT_STOP;
    mode = MODE_FULL_SCREEN;
    Game.RecordMovieGalleryData(fileNo);
}

void cMovie::playTextureMovie()
{
    MwsfdCrePrm prm;
    u32 fileNo = reqFileNo;
    u32 addr = reqTextureAddr;

    flag = reqFlag;
    Memory.resetUserHeap(cMemory::HEAP_MOVIE, 0);
    memset(&prm, 0, sizeof(prm));
    prm.ftype = 1;
    prm.max_bps = MOVIE_BPS_MAX;
    prm.max_width = MOVIE_WIDTH;
    prm.max_height = MOVIE_HEIGHT;
    prm.nfrm_pool_wk = 1;
    prm.max_stm = 2;
    prm.compo_mode = 0;
    prm.wksize = mwPlyCalcWorkCprmSfd(&prm);
    prm.work = Memory.allocHeap(prm.wksize, cMemory::HEAP_MOVIE, 0, 0x80, SOURCE_FILE, 281);
    player = mwPlyCreateSofdec(&prm);
    if (flag & FLAG_LOOP)
        mwPlyStartAfsLp(player, cADX::AFS_LINK_DATA_01, fileNo);
    else
        mwPlyStartAfs(player, cADX::AFS_LINK_DATA_01, fileNo);
    playerStatus = mwPlyGetStat(player);
    oldPlayerStatus = MWE_PLY_STAT_STOP;
    mode = MODE_TEXTURE;
    textureAddr = addr;
    Game.RecordMovieGalleryData(fileNo);
    if (flag & FLAG_POLY) {
        f32 rgba[4];

        poly = grIdDrawManager->ReqIdPoly4FTM();
        poly->SetPriority(cIdObject::PRIORITY_BACK);
        poly->SetSquareRect(0.0f, 0.0f, MOVIE_WIDTH, MOVIE_HEIGHT);
        rgba[0] = 128.0f;
        rgba[1] = 128.0f;
        rgba[2] = 128.0f;
        rgba[3] = 128.0f;
        poly->SetRgba(rgba);
        poly->SetUV(0.0f, 0.0f, 1.0f, MOVIE_HEIGHT / 512.0f); /* the texture is 512 x 512 */
        poly->DrawOff();
        poly->SetTexInfo(TEXTURE_ADDR, MOVIE_WIDTH, SCE_GS_PSMCT32, 9, 9);
    }
}

void cMovie::reqFullScreenMovie(u32 fileNo, u32 flag)
{
    stopMovie();
    requested = 1;
    reqFileNo = fileNo;
    reqTextureAddr = 0;
    reqFlag = flag;
}

void cMovie::reqTextureMovie(u32 fileNo, u32 addr, u32 flag)
{
    stopMovie();
    requested = 1;
    reqFileNo = fileNo;
    reqTextureAddr = addr;
    reqFlag = flag;
}

void cMovie::stopMovie()
{
    if (isAlive()) {
        void *stream = MWSFD_GetStmHn(player);
        MWSTM_GetReadFlg(stream);
        MWSTM_ReqStop(stream);
        stopping = 1;
    } else if (requested == 1) {
        requested = 0;
    }
}

void cMovie::pauseMovie(int on)
{
    if (isAlive())
        mwPlyPause(player, on);
}

int cMovie::isPauseMovie()
{
    return isAlive() ? mwPlyIsPause(player) : 0;
}

int cMovie::isAlive()
{
    return player != NO_PLAYER;
}

/* One frame of the movie: shows its current image. Stopping takes several frames, because the library first has to
   finish reading; a movie that was requested meanwhile starts after that. */
void cMovie::main()
{
    if (isAlive()) {
        if (stopping == 1) {
            oldPlayerStatus = playerStatus;
            playerStatus = mwPlyGetStat(player);
            int reading = MWSTM_GetReadFlg(MWSFD_GetStmHn(player));
            if (mwPlyIsSvrBdr() == 1 && reading == 0) {
                mwPlyDestroy(player);
                player = NO_PLAYER;
                playerStatus = MWE_PLY_STAT_STOP;
                frameNo = NO_FRAME;
                stopping = 0;
                totalFrameNum = NO_FRAME;
                if ((flag & FLAG_POLY) && poly) {
                    grIdDrawManager->ReturnIdObject(poly);
                    poly = NULL;
                }
                if (requested == 1) {
                    if (reqTextureAddr == 0)
                        playFullScreenMovie();
                    else
                        playTextureMovie();
                    requested = 0;
                }
            }
        } else {
            oldPlayerStatus = playerStatus;
            playerStatus = mwPlyGetStat(player);
            switch (playerStatus) {
            case MWE_PLY_STAT_STOP:
            case MWE_PLY_STAT_PREP:
                break;
            case MWE_PLY_STAT_PLAYING:
                if (oldPlayerStatus == MWE_PLY_STAT_PREP) {
                    if ((flag & FLAG_POLY) && poly)
                        poly->DrawOn();
                    totalFrameNum = mwPlyGetTotalFrmNum(player);
                }
                mwPlyGetCurFrm(player, &frame);
                frameNo = frame.frmno;
                if (mode == MODE_FULL_SCREEN) {
                    if (frameNo > totalFrameNum)
                        frameNo -= totalFrameNum * (frameNo / totalFrameNum);
                    if ((frameNo & 1) != Sys.oddField) {
                        do {
                            Sys.oddField = sceGsSyncV(0) == 0;
                        } while (Sys.oddField == 1);
                    }
                }
                if (frame.bufadr) {
                    if (mode == MODE_FULL_SCREEN)
                        transMovieImage2FrameBuffer((u32 *)frame.bufadr, 0, frame.width, frame.height);
                    else
                        transMovieImage2FrameBuffer((u32 *)frame.bufadr, textureAddr, frame.width, frame.height);
                    mwPlyRelCurFrm(player);
                }
                break;
            case MWE_PLY_STAT_PLAYEND:
                Movie.stopMovie();
                break;
            case MWE_PLY_STAT_ERROR:
                break;
            }
        }
    } else if (requested == 1) {
        if (reqTextureAddr == 0)
            playFullScreenMovie();
        else
            playTextureMovie();
        requested = 0;
    }
}

/* In columns of 16 pixels */
void cMovie::transMovieImage2FrameBuffer(u32 *image, u32 addr, int width, int height)
{
    sceGsLoadImage load;
    int i;

    if (width > MOVIE_WIDTH)
        width = MOVIE_WIDTH;
    if (mode == MODE_FULL_SCREEN) {
        static int frameAddr = VinfoSub[VRAM_FRAME0].addr;

        if (Sys.bufferNo == 0)
            frameAddr = VinfoSub[VRAM_FRAME0].addr;
        else
            frameAddr = VinfoSub[VRAM_FRAME1].addr;
        for (i = 0; i < width / 16; i++) {
            sceGsSetDefLoadImage(&load, frameAddr, MOVIE_WIDTH / 64, SCE_GS_PSMCT32, i * 16, 0, 16, height);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&load, image + i * height * 16);
        }
    } else {
        static int texAddr;

        texAddr = addr;
        for (i = 0; i < width / 16; i++) {
            sceGsSetDefLoadImage(&load, texAddr, width / 64, SCE_GS_PSMCT32, i * 16, 0, 16, height);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&load, image + i * height * 16);
        }
    }
}

int cMovie::getStatus()
{
    if (!isAlive())
        return STATUS_NONE;
    if (stopping == 1)
        return STATUS_STOPPING;
    switch (playerStatus) {
    case MWE_PLY_STAT_STOP:
        return STATUS_STOP;
    case MWE_PLY_STAT_PREP:
        return STATUS_PREPARE;
    case MWE_PLY_STAT_PLAYING:
        return STATUS_PLAYING;
    case MWE_PLY_STAT_PLAYEND:
        return STATUS_END;
    case MWE_PLY_STAT_ERROR:
    default:
        return STATUS_ERROR;
    }
}

void cMovie::reqFullScreenTextureMovie(u32 fileNo, u32 flag)
{
    reqTextureMovie(fileNo, TEXTURE_ADDR, flag | FLAG_POLY);
}

u32 cMovie::getFrameNo()
{
    if (isAlive())
        return frameNo;
    return NO_FRAME;
}

u32 cMovie::getTotalFrameNum()
{
    if (isAlive())
        return totalFrameNum;
    return NO_FRAME;
}
