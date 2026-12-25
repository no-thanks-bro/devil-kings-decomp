#ifndef CGAME_H
#define CGAME_H

#include "PlayerFixData.h"
#include "cPlCtrl.h"
#include "cRoom.h"

class cIdBase;
class cIdPoly4FTi;
class cTexManager;

/* What a character carries at the start: a row of PlSelWepTbl. */
struct PL_DEF_WEP_SET
{
    u16 id[2]; /* 0x0: eEmId, 0xFFFF = none */
};

/* The options as the memory card keeps them. */
struct OPTION_SAVE_DATA
{
    int vibration;         /* 0x00 */
    int soundOutput;       /* 0x04: cSoundManager::OUTPUT_TYPE */
    int showLifeBar;       /* 0x08 */
    int cameraReverse;     /* 0x0C: 1 = the right stick moves the camera the other way */
    int volumeBgm;         /* 0x10: in percent */
    int volumeSe;          /* 0x14 */
    int volumeVoice;       /* 0x18 */
    u32 buttonAttack;      /* 0x1C: SCE_PAD.. of each meaning, cPadCheck::PAD_BUTTON_MEANING */
    u32 buttonAttack2;     /* 0x20 */
    u32 buttonSpecial;     /* 0x24 */
    u32 buttonJump;        /* 0x28 */
    u32 buttonR1;          /* 0x2C */
    u32 buttonL1;          /* 0x30 */
    u32 buttonCamera;      /* 0x34 */
    u32 buttonCamera2;     /* 0x38: a second button for it */
};

/* The strength of a character, or what is added to it. */
struct PL_PARAM
{
    int life;    /* 0x00 */
    int attack;  /* 0x04 */
    int defence; /* 0x08 */
};

struct PL_LEVEL_DATA
{
    PL_PARAM param;    /* 0x00 */
    int comboStockMax; /* 0x0C */
    int ryuhaNum;      /* 0x10: how many skills the character has at this level */
    int exp;           /* 0x14: experience for the next level */
};

struct WEAPON_LEVEL_DATA
{
    int level;   /* 0x00 */
    int attack;  /* 0x04 */
    int defence; /* 0x08 */
    int attribute; /* 0x0C: -1 = none */
    u8 field_0x10[4]; /* 0x10: not used */
};

enum
{
    PLAYER_MAX = 16,
    PL_LEVEL_MAX = 20,
    PL_WEAPON_MAX = 6,
    GENERAL_MAX = 21,
    COUNTRY_MAX = 15,
    RYUHA_MAX = 10,       /* the skills of a character */
    RYUHA_USE_MAX = 2,    /* the ones it has with it */
    RYUHA_NONE = 0xFF,
    ENDING_KIND_MAX = 4,  /* one for each difficulty */
    ENDING_ANY = 0xFF,    /* for CheckEndingData() */
    PLUS_ITEM_MAX = 3,
    ITEM_MAX = 80,        /* the list of the menu shows as many */
    BATTLE_MAX = 8,       /* battles of a story */
    DIFFICULTY_EASY = 0,  /* the names of the texts of cRoomResult */
    DIFFICULTY_NORMAL = 1,
    DIFFICULTY_HARD = 2,
    DIFFICULTY_EXTRA = 3, /* a lot decides about the real one, PLAYER_STATUS::difficultyExtra */
    DIFFICULTY_NONE = 0xFF, /* not chosen yet */
    GALLERY_NONE = 0xFF
};

/* The lords: a place in PLAYER_STATUS::general; the first 16 are the characters too (PLAYER_STATUS). The names of CharacterNameTbl. */
enum LORD
{
    LORD_TOSHIIE = 0,
    LORD_MASAMUNE = 1,
    LORD_YUKIMURA = 2,
    LORD_NOBUNAGA = 3,
    LORD_NOUHIME = 4,
    LORD_SHINGEN = 5,
    LORD_KENSHIN = 6,
    LORD_RANMARU = 7,
    LORD_ITSUKI = 8,
    LORD_SASUKE = 9,
    LORD_MITSUHIDE = 10,
    LORD_XAVIER = 11,
    LORD_SHIMADSU = 12,
    LORD_TADAKATSU = 13,
    LORD_MATSU = 14,
    LORD_KASUGA = 15,
    LORD_HOUJO = 16,
    LORD_MOURI = 17,
    LORD_TOKUGAWA = 18,
    LORD_CHOSOGABE = 19,
    LORD_IMAGAWA = 20,
    LORD_NONE = 0xFF
};

/* The countries, as bits: Shingen has two at the start, and each of them lies in a part of its own */
enum
{
    SHINGEN_COUNTRIES = (1 << 4) | (1 << 5),
    COUNTRY_PART_1 = 0x5F,  /* with 4 */
    COUNTRY_PART_2 = 0x7FA0 /* with 5 */
};

enum
{
    OMIKUJI_NONE = 6,       /* cGame::omikujiType */
    FREE_LEVEL_STORY = 0xFF /* cGame::freeLevel: the one of the story mode */
};

/* A lord in the war of the story mode. */
struct GENERAL_STATUS
{
    u8 isAlive;     /* 0x00: 0 = beaten, somebody else has his countries */
    u8 isPlayer;    /* 0x01: 1 = the lord whom the player has; nothing reads it */
    u8 master;      /* 0x02: LORD: the lord he serves, who holds his countries for him; LORD_NONE = none */
    u8 rank;        /* 0x03: his place in the order of strength, 0 = the strongest; a lord of the CPU attacks only weaker ones */
    u8 battleRate;  /* 0x04: of 16: how often he attacks in the battles of the CPU */
    u8 no;          /* 0x05 */
    u8 field_0x06[2]; /* 0x06: padding */
    int countryFlag;   /* 0x08: a bit for each country that he holds */
};

/* A country on the map. */
struct COUNTRY_STATUS
{
    u8 no;          /* 0x00 */
    u8 owner;       /* 0x01: LORD: who holds it */
    u8 field_0x02;  /* 0x02: only set to 0xFF, also when the owner changes */
    u8 field_0x03;  /* 0x03: padding */
    int neighbourFlag; /* 0x04: a bit for each country next to it */
};

/* The beginning of GENERAL_STATUS and COUNTRY_STATUS. */
struct GENERAL_INIT_DATA
{
    u8 isAlive;      /* 0x00 */
    u8 master;       /* 0x01 */
    u8 battleRate;   /* 0x02 */
    int countryFlag; /* 0x04 */
};

struct COUNTRY_INIT_DATA
{
    u8 owner;          /* 0x00 */
    u8 field_0x01;     /* 0x01: 0xFF in each row; for COUNTRY_STATUS::field_0x02 */
    int neighbourFlag; /* 0x04 */
};

/* How a battle of the story mode ended. */
struct BATTLE_RECORD
{
    u32 frame; /* 0x0: how long it took */
    int KONum; /* 0x4: beaten enemies */
    u8 no;     /* 0x8: STAGE: where it was */
};

/* What is kept for each character. The pairs are for the two modes, cGame::mode. */
struct PLAYER_STATUS
{
    u32 exp;                             /* 0x000 */
    int countryFlag;                     /* 0x004: a bit for each country of the lord whom he has beaten last: won just now */
    int beatenLordFlag;                  /* 0x008: a bit for each lord that he has beaten */
    u8 lastLord[2];                      /* 0x00C: LORD: whom he fights, or has fought last, for the two modes */
    u8 resultLord[2];                    /* 0x00E: lastLord of the last result screen, for the messages after it; LORD_NONE = none */
    u8 level;                            /* 0x010 */
    u8 battleNum[2];                     /* 0x011: rows of battle[] in use, for the two modes */
    u8 battleCounter[2];                 /* 0x013: battles that are over in this war (free mode: BattleCounterData); the enemies get stronger with it */
    u8 hasRyuha[6];                      /* 0x015: 1 = the character has this skill */
    u8 weaponLevel[PL_WEAPON_MAX];       /* 0x01B: goes to cGame::weaponData */
    u8 countryNum;                       /* 0x021: how many countries he holds */
    u8 stageRest;                        /* 0x022: GUESS: 1 = the last battle; nothing sets it, so it is not known what it counts */
    u8 difficulty[2];                    /* 0x023 */
    u8 difficultyExtra[2];               /* 0x025 */
    u8 endingNum;                        /* 0x027: GUESS: 0 = the order of strength of the lords is the fixed one of the first war; nothing sets it */
    u8 extraStage;                       /* 0x028: the battle that comes on top at the end of the war: STAGE_HONNOUJI_A, STAGE_HONNOUJI_B, STAGE_NONE */
    u8 progressNo;                       /* 0x029: a place in CPU_battle_defence_data */
    u8 rankNo;                           /* 0x02A: a row of CPU_power_rank_data2 */
    u8 field_0x02b[3];                   /* 0x02B: not used */
    u8 ryuha[RYUHA_USE_MAX];             /* 0x02E: RYUHA_NONE = empty */
    u8 wepNo;                            /* 0x030 */
    u8 wepLevel;                         /* 0x031 */
    u8 item[PLUS_ITEM_MAX];              /* 0x032: 0xFF = none */
    u8 field_0x035[3];                   /* 0x035: padding */
    GENERAL_STATUS general[GENERAL_MAX]; /* 0x038 */
    COUNTRY_STATUS country[COUNTRY_MAX]; /* 0x134 */
    BATTLE_RECORD battle[BATTLE_MAX];    /* 0x1AC */
};

/* Everything that the memory card keeps. */
struct GAME_SAVE_DATA
{
    PLAYER_STATUS player[PLAYER_MAX];         /* 0x0000 */
    u8 itemLevel[ITEM_MAX];                   /* 0x20C0 */
    int usablePlayer;                         /* 0x2110: a bit for each character that can be chosen */
    u32 clearStage;                           /* 0x2114: a bit for each stage that was won */
    int field_0x2118;                         /* 0x2118: not used */
    u8 ending[ENDING_KIND_MAX][PLAYER_MAX];   /* 0x211C: how often each one was seen, by DIFFICULTY_... */
    u8 difficultyNum;                         /* 0x215C: how many can be chosen */
    u8 field_0x215d[0x1B];                    /* 0x215D: not used */
    u32 clearStageGallery;                    /* 0x2178: the same, set together with clearStage; the gallery reads this one */
    u32 musicGallery[2];                      /* 0x217C: a bit for each piece that was heard */
    u32 movieGallery[2];                      /* 0x2184 */
    OPTION_SAVE_DATA option;                  /* 0x218C */
    u8 field_0x21c8[0x3AC];                   /* 0x21C8: not used */
};

/* The whole game: which part of it runs, and the player's data. */
class cGame
{
public:
    /* The parts of the game. */
    enum GAME_R1
    {
        R1_BOOT_PAD_CHECK = 0,
        R1_1 = 1,
        R1_2 = 2,
        R1_LOGO = 3,
        R1_TITLE = 4,
        R1_PLAYER_SELECT = 5,
        R1_STAGE_SELECT = 6,
        R1_WEAPON_SELECT = 7,
        R1_ROOM_MAIN = 8,
        R1_ROOM_RESULT = 9,
        R1_MISSION_ACCOMPLISHMENT = 10,
        R1_11 = 11,
        R1_MEMORY_CARD = 12,
        R1_GALLERY = 13,
        R1_OPTION = 14,
        R1_MAX = 15
    };
    /* gameFlag */
    enum
    {
        GAME_FLAG_DRAW = 1 << 0 /* the battle is drawn */
    };
    /* What was chosen in the title. */
    enum GAME_MODE
    {
        GAME_MODE_NONE = 0,
        GAME_MODE_STORY = 1, /* the difficulty is kept */
        GAME_MODE_FREE = 2
    };
    /* routine_0 */
    enum
    {
        R0_INIT = 0,
        R0_MAIN = 2
    };
    /* stageSelectStart: how the choice of the stage begins, in the order of cStageSelect::STEP_... */
    enum STAGE_SELECT_START
    {
        START_MAP = 0,            /* a new war: straight to the map */
        START_AFTER_RESULT = 1,   /* a battle was won */
        START_AFTER_RESULT_2 = 2,
        START_AFTER_DEFENCE = 3,  /* the own country was defended */
        START_HONNOUJI = 4,       /* extraStage is STAGE_HONNOUJI_A */
        START_HONNOUJI_2 = 5      /* extraStage is STAGE_HONNOUJI_B */
    };
    enum
    {
        LOADING_BRIGHTER = 1,
        LOADING_DARKER = -1
    };

    cGame();
    virtual ~cGame();
    void init();
    void main();
    void gameR1BootPadCheck();
    void gameR1Logo();
    void gameR1Title();
    void gameR1PlayerSelect();
    void gameR1WeaponSelect();
    void gameR1StageSelect();
    void gameR1RoomMain();
    void gameR1RoomResult();
    void gameR1MemoryCard();
    void gameR1MissionAccomplishment();
    void gameR1Gallery();
    void gameR1_Option();
    cRoom *get_pRoom();
    int isRainyStage(u16 no);
    void softReset();
    void loadingDispInit();
    void loadingDispMove();
    void loadingDispRelease();
    void systemChangeToID();
    void systemChangeToStage();
    int get_playerArmy(u32 no);
    int get_stageEnemyArmy(u32 no);
    void setShowLifeBar(u32 on);
    u32 getShowLifeBar();
    void setDefaultOption(bool all);
    void getOptionConfig(OPTION_SAVE_DATA *option);
    void setOptionConfig(const OPTION_SAVE_DATA *option);
    int CheckClearStage(u32 no);
    int CheckLastBattle();
    void RecordMusicGalleryData(u32 fileNo);
    void RecordMovieGalleryData(u32 fileNo);
    u32 get_GalleryMovie_Code(s8 no);
    int check_GalleryMovie_Code(u32 code);
    int CheckMovieGalleryData(u32 no);
    void SetupSaveDataPack();
    void init_country_status(u16 no);
    void init_general_status(u16 no);
    void ResetIDWork();
    u8 GetRealDifficulty();
    int CheckEndingData(u16 no, u8 difficulty);
    void SetupPlusParameterI(u16 item, u32 level, u32 no);
    void SetupPlusParameterW(u16 no, u32 weapon);
    void SetupPlusParameter(u16 no);
    u16 ConvertPLID(u16 no);
    u16 ConvertPLID2(u16 no);
    int get_ryuhaNo(u8 no);
    int get_routine_0() { return routine_0; }
    int get_routine_1() { return routine_1; }
    void set_routine_1_next(GAME_R1 next) { routine_1_next = next; }
    u32 *get_ref_gameFlag() { return &gameFlag; }
    void set_playerNo(int no) { playerNo = no; }
    u16 get_playerNo() { return playerNo; }
    void set_plWepNo(int no) { data.player[selectPlayerNo].wepNo = no; }
    void set_plWepLevel(u8 level) { data.player[selectPlayerNo].wepLevel = level; }
    u8 get_plWepNo() { return data.player[selectPlayerNo].wepNo; }
    u8 get_plWepLevel() { return data.player[selectPlayerNo].wepLevel; }
    void set_roomNo(u16 no) { roomNo = no; }
    u16 get_roomNo() { return roomNo; }
    /* roomNo in its two halves */
    u8 get_room() { return roomPart.room; }
    u8 get_stage() { return roomPart.stage; }
    void set_plWepSet(PL_DEF_WEP_SET *set) { plWepSet = set; }
    PL_DEF_WEP_SET *get_plWepSet() { return plWepSet; }
    void set_ryuhaNo(u8 no, u8 ryuha) { data.player[selectPlayerNo].ryuha[no] = ryuha; }
    void set_ryuhaNum(u8 num) { ryuhaNum = num; }
    u8 get_ryuhaNum() { return ryuhaNum; }
    void set_loadingXywh(int x, int y, int w, int h)
    {
        loadingXywh[0] = x;
        loadingXywh[1] = y;
        loadingXywh[2] = w;
        loadingXywh[3] = h;
    }
    void set_loadingColor(int r, int g, int b, int a)
    {
        loadingColor[0] = r;
        loadingColor[1] = g;
        loadingColor[2] = b;
        loadingColor[3] = a;
    }
    void set_loadingUv(int u, int v, int w, int h)
    {
        loadingUv[0] = u;
        loadingUv[1] = v;
        loadingUv[2] = w;
        loadingUv[3] = h;
    }
    void set_core0BankNo(u32 no) { core0BankNo = no; }
    u32 get_core0BankNo() { return core0BankNo; }
    void setTitleR1(u32 r1) { titleR1 = r1; }
    u32 getTitleR1() { return titleR1; }
    u32 getTitleLastSelectItem() { return titleLastSelectItem; }
    void setTitleLastSelectItem(u32 item) { titleLastSelectItem = item; }

    int gameMode;                     /* 0x0000: GAME_MODE */
    int mode;                         /* 0x0004: which one of the pairs in PLAYER_STATUS, 0 or 1 */
    u8 lordOfRank[GENERAL_MAX];       /* 0x0008: the lord at each place of GENERAL_STATUS::rank, LORD_NONE = not known yet */
    u8 field_0x001d[3];               /* 0x001D: padding */
    int plAttr[PLAYER_MAX];           /* 0x0020 */
    GAME_SAVE_DATA save;              /* 0x0060: as it goes to the memory card */
    GAME_SAVE_DATA data;              /* 0x25D4: as it is now */
    PL_LEVEL_DATA levelData[PLAYER_MAX][PL_LEVEL_MAX];    /* 0x4B48 */
    WEAPON_LEVEL_DATA weaponData[PLAYER_MAX][PL_WEAPON_MAX]; /* 0x6948 */
    u8 itemNew[ITEM_MAX];             /* 0x70C8: 1 = found in the last battle */
    u8 weaponNew[PL_WEAPON_MAX];      /* 0x7118 */
    u8 isWarResetUnsaved[PLAYER_MAX]; /* 0x711E: 1 = the war was won and begins anew, but that was not saved: no "continue" */
    u8 field_0x712e[2];               /* 0x712E: only [0], set to 0 */
    u32 musicGalleryNew[2];           /* 0x7130: heard in this battle; goes into GAME_SAVE_DATA::musicGallery with its result */
    u8 field_0x7138;                  /* 0x7138: not used */
    u8 selectStage;                   /* 0x7139: STAGE_PLACE, or a STAGE for the battles that the player does not choose; never read */
    u8 selectRoom;                    /* 0x713A: the stage itself, STAGE */
    u8 field_0x713b;                  /* 0x713B: padding */
    int memoryCardMode;               /* 0x713C: cMemoryCard::MODE, why its screen is open */
    int optionLine;                   /* 0x7140: cOption::startLine */
    u8 difficulty[PLAYER_MAX];        /* 0x7144 */
    u8 difficultyExtra[PLAYER_MAX];   /* 0x7154 */
    f32 expBarW;                      /* 0x7164: how long the bar of the experience is in the menus */
    u8 battleCounter[PLAYER_MAX];     /* 0x7168: the one of PLAYER_STATUS for the mode; never read */
    u8 extraStage[PLAYER_MAX];        /* 0x7178: the one of PLAYER_STATUS; never read */
    u8 countryNum[PLAYER_MAX];        /* 0x7188: the one of PLAYER_STATUS; never read */
    int stageSelectStart;             /* 0x7198: STAGE_SELECT_START */
    u8 countryStays;                  /* 0x719C: 1 = the own country was defended: the winner does not get the countries of the other lord */
    u8 lordEscapes;                   /* 0x719D: the beaten lord escapes with a part of his countries */
    u8 battleStartNum[2];             /* 0x719E: battles begun, for the two modes, at most 0xFF; never read */
    u8 freeLevel[PLAYER_MAX];         /* 0x71A0: the level for the free mode, or FREE_LEVEL_STORY */
    int freeExp[PLAYER_MAX];          /* 0x71B0 */
    u16 playerId[2];                  /* 0x71F0: ConvertPLID() of the first character */
    u8 omikujiType;                   /* 0x71F4: the lot that was drawn for DIFFICULTY_EXTRA, OMIKUJI_NONE = none */
    u8 field_0x71f5;                  /* 0x71F5: padding */
    u16 selectPlayerNo;               /* 0x71F6: its place in GAME_SAVE_DATA::player */
    u16 storyCursor;                  /* 0x71F8: as freeCursor, for the story mode; only set to 0 */
    u16 freeCursor;                   /* 0x71FA: where the cursor stood in the choice of a character */
    int battleFrame;                  /* 0x71FC: how long the last battle took */
    int isSoftReset;                  /* 0x7200 */
    PL_PARAM plusWeapon;              /* 0x7204: what the weapon adds */
    PL_PARAM plusItem[PLUS_ITEM_MAX]; /* 0x7210 */
    int field_0x7234;                 /* 0x7234: not used */
    PL_PARAM plusTotal;               /* 0x7238 */
    f32 gaugeLife;                    /* 0x7244: how long the bars of the menu are */
    f32 gaugeAttack;                  /* 0x7248 */
    f32 gaugeDefence;                 /* 0x724C */
    int routine_0;                    /* 0x7250 */
    int routine_1;                    /* 0x7254: GAME_R1 */
    u8 field_0x7258[8];               /* 0x7258: not used */
    int routine_1_next;               /* 0x7260 */
    u32 gameFlag;                     /* 0x7264 */
    union
    {
        u16 roomNo;                   /* 0x7268 */
        struct
        {
            u8 room;
            u8 stage;
        } roomPart;
    };
    u8 field_0x726a[2];               /* 0x726A: padding */
    u32 showLifeBar;                  /* 0x726C */
    u8 field_0x7270[2];               /* 0x7270: not used */
    u8 ryuhaNum;                      /* 0x7272 */
    u8 field_0x7273;                  /* 0x7273: padding */
    u16 playerNo;                     /* 0x7274 */
    u8 field_0x7276[2];               /* 0x7276: padding */
    PL_DEF_WEP_SET *plWepSet;         /* 0x7278 */
    cIdBase *idBase;                  /* 0x727C: the part of the game that runs; a cRoom in a battle */
    cIdPoly4FTi *loadingObj;          /* 0x7280 */
    cTexManager *texManager;          /* 0x7284 */
    u8 field_0x7288[8];               /* 0x7288: not used */
    int loadingXywh[4];               /* 0x7290 */
    int loadingColor[4];              /* 0x72A0 */
    int loadingUv[4];                 /* 0x72B0 */
    int loadingFade;                  /* 0x72C0: LOADING_BRIGHTER, LOADING_DARKER */
    u8 field_0x72c4[0xC];             /* 0x72C4: not used */
    u32 core0BankNo;                  /* 0x72D0 */
    u32 titleR1;                      /* 0x72D4 */
    int field_0x72d8;                 /* 0x72D8: only set to 0 */
    u32 titleLastSelectItem;          /* 0x72DC */
    /* 0x72E0: virtual table */
    /* size 0x72E4 */
};

/* The first task: the game itself. */
void GameTask();

extern cGame Game;

/* The bars of the menus for the strength of a character: the largest values, and the width that they have then. */
#define GAUGE_LIFE_MAX 80000.0f
#define GAUGE_ATTACK_MAX 3000.0f
#define GAUGE_DEFENCE_MAX 3000.0f
#define GAUGE_W 130.0f

/* What the character has that is chosen */
#define SELECT_PLAYER Game.data.player[Game.selectPlayerNo]

/* In a module: how a war begins. */
extern COUNTRY_INIT_DATA country_init_data[COUNTRY_MAX];
extern GENERAL_INIT_DATA general_init_data[][GENERAL_MAX];

#endif
