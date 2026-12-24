#include "cGame.h"
#include "cADX.h"
#include "cCamera.h"
#include "cPlCtrl.h"
#include "cSndSE.h"
#include "cSoundManager.h"
#include "cVib.h"
#include "global.h"
#include "include_asm.h"
#include "pad.h"

/* Which place in the gallery a piece of music has. */
struct MUSIC_GALLERY_CONVERT
{
    u8 no;    /* GALLERY_NONE = not in the gallery */
    u8 isNew; /* GUESS: goes into cGame::musicGalleryNew */
};

enum
{
    GALLERY_MOVIE_MAX = 29
};

extern MUSIC_GALLERY_CONVERT MusicGalleryConvertData[52];
extern u8 MovieGalleryConvertData[40];
extern u32 MovieGalleryCode[GALLERY_MOVIE_MAX];
extern s8 PlusParmeterData[];
extern u16 ConvertPLIData[];
extern u16 ConvertPLIData2[];

INCLUDE_ASM(GameTask__Fv);

cGame::cGame()
{
    routine_0 = R0_INIT;
    field_0x72d8 = 0;
    titleLastSelectItem = 0;
}

cGame::~cGame()
{
}

INCLUDE_ASM(init__5cGame);

INCLUDE_ASM(main__5cGame);

INCLUDE_ASM(gameR1BootPadCheck__5cGame);

INCLUDE_ASM(gameR1Logo__5cGame);

INCLUDE_ASM(gameR1Title__5cGame);

INCLUDE_ASM(gameR1PlayerSelect__5cGame);

INCLUDE_ASM(gameR1WeaponSelect__5cGame);

INCLUDE_ASM(gameR1StageSelect__5cGame);

INCLUDE_ASM(gameR1RoomMain__5cGame);

INCLUDE_ASM(gameR1RoomResult__5cGame);

INCLUDE_ASM(gameR1MemoryCard__5cGame);

INCLUDE_ASM(gameR1MissionAccomplishment__5cGame);

INCLUDE_ASM(gameR1Gallery__5cGame);

INCLUDE_ASM(gameR1_Option__5cGame);

cRoom *cGame::get_pRoom()
{
    if (routine_1 == R1_ROOM_MAIN)
        return (cRoom *)idBase;
    return NULL;
}

int cGame::isRainyStage(u16 no)
{
    int rainy = 0;

    if (no == 4 || no == 12)
        rainy = 1;
    return rainy;
}

INCLUDE_ASM(softReset__5cGame);

INCLUDE_ASM(loadingDispInit__5cGame);

INCLUDE_ASM(loadingDispMove__5cGame);

INCLUDE_ASM(loadingDispRelease__5cGame);

INCLUDE_ASM(systemChangeToID__5cGame);

INCLUDE_ASM(systemChangeToStage__5cGame);

int cGame::get_playerArmy(u32 no)
{
    return PlayerArmyTbl[no];
}

int cGame::get_stageEnemyArmy(u32 no)
{
    return RoomEnemyArmyTbl[no];
}

void cGame::setShowLifeBar(u32 on)
{
    showLifeBar = on;
}

u32 cGame::getShowLifeBar()
{
    return showLifeBar;
}

/* all: also what a new game does not change */
void cGame::setDefaultOption(bool all)
{
    Vib.setVibOnOff(1);
    Adx.setUserVolumeRateStream(100);
    Adx.setUserVolumeRateVoice(100);
    SndSE.setUserVolumeRateSE(100);
    setShowLifeBar(1);
    if (all == true) {
        SoundManager.setOutputType(cSoundManager::OUTPUT_STEREO);
        CamWork.reverseY = 0;
        CamWork.reverseX = 0;
        PadCheck.setDefaultPadButton();
    }
}

void cGame::getOptionConfig(OPTION_SAVE_DATA *option)
{
    option->vibration = Vib.getVibOnOff();
    option->soundOutput = SoundManager.getOutputType();
    option->showLifeBar = Game.getShowLifeBar();
    option->cameraReverse = CamWork.reverseY;
    option->volumeBgm = Adx.get_userVolumeRateStream();
    option->volumeSe = SndSE.get_userVolumeRateSE();
    option->volumeVoice = Adx.get_userVolumeRateVoice();
    option->buttonAttack = PadCheck.getButtonSetting(cPadCheck::BUTTON_ATTACK, 0);
    option->buttonAttack2 = PadCheck.getButtonSetting(cPadCheck::BUTTON_ATTACK_2, 0);
    option->buttonSpecial = PadCheck.getButtonSetting(cPadCheck::BUTTON_SPECIAL, 0);
    option->buttonJump = PadCheck.getButtonSetting(cPadCheck::BUTTON_JUMP, 0);
    option->buttonR1 = PadCheck.getButtonSetting(cPadCheck::BUTTON_R1, 0);
    option->buttonL1 = PadCheck.getButtonSetting(cPadCheck::BUTTON_L1, 0);
    option->buttonCamera = PadCheck.getButtonSetting(cPadCheck::BUTTON_CAMERA, 0);
    option->buttonCamera2 = PadCheck.getButtonSetting(cPadCheck::BUTTON_CAMERA, 1);
}

void cGame::setOptionConfig(const OPTION_SAVE_DATA *option)
{
    Vib.setVibOnOff(option->vibration);
    SoundManager.setOutputType((cSoundManager::OUTPUT_TYPE)option->soundOutput);
    Game.setShowLifeBar(option->showLifeBar);
    CamWork.reverseY = option->cameraReverse;
    CamWork.reverseX = option->cameraReverse;
    Adx.setUserVolumeRateStream(option->volumeBgm);
    SndSE.setUserVolumeRateSE(option->volumeSe);
    Adx.setUserVolumeRateVoice(option->volumeVoice);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_ATTACK, 0, option->buttonAttack);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_ATTACK_2, 0, option->buttonAttack2);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_SPECIAL, 0, option->buttonSpecial);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_JUMP, 0, option->buttonJump);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_R1, 0, option->buttonR1);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_L1, 0, option->buttonL1);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_CAMERA, 0, option->buttonCamera);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_CAMERA, 1, option->buttonCamera2);
}

int cGame::CheckClearStage(u32 no)
{
    if (Game.data.clearStage & (1 << no))
        return 1;
    return 0;
}

int cGame::CheckLastBattle()
{
    return Game.data.player[Game.selectPlayerNo].stageRest == 1;
}

/* The music of the game has the files from 2 on. */
void cGame::RecordMusicGalleryData(u32 fileNo)
{
    int no = fileNo - 2;

    if (no >= 50)
        return;
    if (no < 0)
        return;
    u8 galleryNo = MusicGalleryConvertData[no].no;
    if (galleryNo != GALLERY_NONE) {
        u8 word = galleryNo >> 5;
        u8 bit = galleryNo & 31;

        if (MusicGalleryConvertData[no].isNew == 0)
            Game.data.musicGallery[word] |= 1 << bit;
        else
            musicGalleryNew[word] |= 1 << bit;
    }
}

void cGame::RecordMovieGalleryData(u32 fileNo)
{
    int no = fileNo - 2;

    if (no >= 40)
        return;
    if (no < 0)
        return;
    u8 galleryNo = MovieGalleryConvertData[no];
    if (galleryNo != GALLERY_NONE) {
        u8 word = galleryNo >> 5;
        u8 bit = galleryNo & 31;

        Game.data.movieGallery[word] |= 1 << bit;
    }
}

u32 cGame::get_GalleryMovie_Code(s8 no)
{
    return MovieGalleryCode[no];
}

int cGame::check_GalleryMovie_Code(u32 code)
{
    for (u32 i = 0; i < GALLERY_MOVIE_MAX; i++) {
        if (code == MovieGalleryCode[i])
            return CheckMovieGalleryData(i);
    }
    return 0;
}

int cGame::CheckMovieGalleryData(u32 no)
{
    u8 word = no >> 5;
    u8 bit = no & 31;

    if (Game.data.movieGallery[word] & (1 << bit))
        return 1;
    return 0;
}

void cGame::SetupSaveDataPack()
{
    getOptionConfig(&data.option);
    if (isStory == 1) {
        difficulty[selectPlayerNo] = data.player[selectPlayerNo].difficulty[mode];
        difficultyExtra[selectPlayerNo] = data.player[selectPlayerNo].difficultyExtra[mode];
    }
    save = data;
}

void cGame::init_country_status(u16 no)
{
    for (s8 i = 0; i < COUNTRY_MAX; i++) {
        Game.data.player[no].country[i].no = i;
        Game.data.player[no].country[i].field_0x01 = country_init_data[i].field_0x00;
        Game.data.player[no].country[i].field_0x02 = country_init_data[i].field_0x01;
        Game.data.player[no].country[i].field_0x04 = country_init_data[i].field_0x04;
    }
}

void cGame::init_general_status(u16 no)
{
    const GENERAL_INIT_DATA *init = general_init_data[no];
    s8 i;

    for (i = 0; i < GENERAL_MAX; i++)
        Game.generalState[i] = 0xFF;
    for (i = 0; i < GENERAL_MAX; i++) {
        Game.data.player[no].general[i].no = i;
        Game.data.player[no].general[i].field_0x00 = init->field_0x00;
        Game.data.player[no].general[i].field_0x02 = init->field_0x01;
        Game.data.player[no].general[i].field_0x04 = init->field_0x02;
        Game.data.player[no].general[i].field_0x08 = init->field_0x04;
        Game.data.player[no].general[i].field_0x01 = 0;
        init++;
    }
}

/* Back to what the memory card has. */
void cGame::ResetIDWork()
{
    s16 i;

    for (i = 0; i < 16; i++) {
        Game.field_0x71a0[i] = 0xFF;
        Game.field_0x71b0[i] = 0;
    }
    data = save;
    for (i = 0; i < PLAYER_MAX; i++) {
        Game.difficulty[i] = Game.save.player[i].difficulty[0];
        Game.difficultyExtra[i] = Game.save.player[i].difficultyExtra[0];
    }
    Game.playerId[0] = ConvertPLID(0);
    Game.playerId[1] = ConvertPLID(0);
    for (i = 0; i < PLAYER_MAX; i++)
        Game.field_0x711e[i] = 0;
}

u8 cGame::GetRealDifficulty()
{
    u8 now = Game.data.player[Game.selectPlayerNo].difficulty[Game.mode];

    if (now == DIFFICULTY_EXTRA)
        return Game.data.player[Game.selectPlayerNo].difficultyExtra[Game.mode];
    return now;
}

/* Has the player seen this ending of the character no? */
int cGame::CheckEndingData(u16 no, u8 kind)
{
    switch (kind) {
    case ENDING_ANY:
        for (s16 i = 0; i < ENDING_KIND_MAX; i++) {
            if (Game.data.ending[i][no])
                return 1;
        }
        return 0;
    case 0:
    case 1:
    case 3:
        return Game.data.ending[kind][no] != 0;
    }
    return 0;
}

/* What an item adds; kind: life, attack ... in the order of PlusParmeterData. */
void cGame::SetupPlusParameterI(u16 kind, u32 item, u32 no)
{
    /* FAKE: written as plusItem[no].life the compiler makes one address of the three */
    PL_PARAM *lifes = (PL_PARAM *)&plusItem[0].life;
    PL_PARAM *attacks = (PL_PARAM *)&plusItem[0].attack;
    PL_PARAM *defences = (PL_PARAM *)&plusItem[0].defence;
    int *life = &lifes[no].life;
    int *attack = &attacks[no].life;
    int *defence = &defences[no].life;

    *life = 0;
    *attack = 0;
    *defence = 0;
    if (kind == 3)
        return;
    if (kind >= 4)
        return;

    int plus = PlCtrl.get_PlEquipUpData(PlusParmeterData[kind], item);

    switch (kind) {
    case 0:
        *attack += plus;
        break;
    case 1:
        *defence += plus;
        break;
    case 2:
        *life += plus;
        break;
    case 3:
        *life += plus;
        break;
    }
}

void cGame::SetupPlusParameterW(u16 no, u32 weapon)
{
    plusWeapon.life = 0;
    plusWeapon.attack = Game.weaponData[no][weapon].attack;
    plusWeapon.defence = Game.weaponData[no][weapon].defence;
}

void cGame::SetupPlusParameter(u16 no)
{
    plusTotal.life = plusWeapon.life;
    plusTotal.attack = plusWeapon.attack;
    plusTotal.defence = plusWeapon.defence;
    for (s16 i = 0; i < PLUS_ITEM_MAX; i++) {
        plusTotal.life += plusItem[i].life;
        plusTotal.attack += plusItem[i].attack;
        plusTotal.defence += plusItem[i].defence;
    }
    gaugeLife = Game.levelData[no][Game.data.player[no].level].param.life + plusTotal.life;
    gaugeAttack = Game.levelData[no][Game.data.player[no].level].param.attack + plusTotal.attack;
    gaugeDefence = Game.levelData[no][Game.data.player[no].level].param.defence + plusTotal.defence;
    gaugeLife = gaugeLife / 80000.0f * 130.0f;
    gaugeAttack = gaugeAttack / 3000.0f * 130.0f;
    gaugeDefence = gaugeDefence / 3000.0f * 130.0f;
}

u16 cGame::ConvertPLID(u16 no)
{
    return ConvertPLIData[no];
}

u16 cGame::ConvertPLID2(u16 no)
{
    return ConvertPLIData2[no];
}

INCLUDE_ASM(get_ryuhaNo__5cGameUc);

INCLUDE_ASM(__static_initialization_and_destruction_0$cGame);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cGame.cppPOaaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cGame.cpputbaaa);
