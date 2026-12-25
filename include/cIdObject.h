#ifndef CIDOBJECT_H
#define CIDOBJECT_H

#include "types.h"
#include "vec.h"

/* In place of a number in Vinfo: no texture. */
enum
{
    VINFO_NO_NONE = 0xFFFFFFFF
};

/* A texture and the part of it that is shown. */
struct TEX
{
    VEC uv;    /* 0x00: left, top, right, bottom, 0 to 1 */
    u32 texNo; /* 0x10 */
    /* size 0x20 */
};

/* How a picture of the menus looks: what the screens fill in and hand to setPoly(). The kinds need different parts of it. */
struct PolyData
{
    enum POLY_KIND
    {
        KIND_F = 1,  /* one colour */
        KIND_G = 2,  /* a colour for each corner */
        KIND_FT = 3, /* the same two with a texture */
        KIND_GT = 4
    };

    VEC xywh;     /* 0x00: its place, seen from the parent; center says what x and y mean */
    VEC rot;      /* 0x10 */
    int priority; /* 0x20: 1 (in front) to 31 (behind) */
    u32 center;   /* 0x24: cIdObject::CENTER */
    int blendType; /* 0x28: cIdObject::BLEND */
    u8 kind;      /* 0x2C: POLY_KIND */
    VEC rgba;     /* 0x30: 128 = the colour as it is */
    union
    {
        TEX ft;         /* 0x40 */
        struct
        {
            VEC rgba1;  /* 0x40 */
            VEC rgba2;  /* 0x50 */
            VEC rgba3;  /* 0x60 */
            TEX tex;    /* 0x70: only with a texture */
        } g;
    };
    /* size 0x90 */
};

/* The first values: 50 x 50 at the upper left, white, behind all others; all of the texture 0. */
void initPolyF(PolyData *data);
void initPolyFT(PolyData *data);
void initPolyG(PolyData *data);
void initPolyGT(PolyData *data);

/* center: cIdObject::CENTER. They return out. */
f32 *RectToXYWH(f32 *out, const f32 *rect, u32 center);
f32 *XYWHToRect(f32 *out, const f32 *xywh, u32 center);
/* Moves xywh by add and returns it: to the right and down when it is centred, the other way when it is fixed to the right or
   lower edge, not at all without a flag. */
f32 *addXYWH_XY_dir(f32 *xywh, f32 *add, u32 center);

/* A picture of the menus and of the displays during the fight. */
class cIdObject
{
public:
    enum KIND
    {
        KIND_3F = 0,
        KIND_4F = 1,
        KIND_4FT = 2,
        KIND_4FTM = 3,
        KIND_4FTI = 4,
        KIND_4G = 5,
        KIND_4GT = 6,
        KIND_CHAR = 7
    };

    /* What set() and setPoly() take over. */
    enum UPDATE_FLAG
    {
        UPDATE_XYWH = 0x01,
        UPDATE_RGBA = 0x02,
        UPDATE_ROT = 0x04,
        UPDATE_UV = 0x08,
        UPDATE_RGBA_EX = 0x10 /* the colours of the other corners */
    };

    enum BLEND
    {
        BLEND_ALPHA = 0,
        BLEND_ADD = 1
    };

    /* Which point of the picture x and y are; without a flag the left or the upper edge. */
    enum CENTER
    {
        CENTER_X = 0x01,
        CENTER_RIGHT = 0x02,
        CENTER_Y = 0x10,
        CENTER_BOTTOM = 0x20
    };

    enum
    {
        PRIORITY_FRONT = 1,
        PRIORITY_BACK = 31,
        PRIORITY_NUM = 32
    };

    /* The chain in which it is drawn. */
    enum OT_TYPE
    {
        OT_TYPE_ID = 0,  /* the one of the menus */
        OT_TYPE_GAME = 1 /* the one of the fight; the program tests only for "not 0" */
    };

    /* When a pixel is drawn. */
    enum Z_TEST
    {
        Z_TEST_ALWAYS = 1,
        Z_TEST_GEQUAL = 2 /* not behind what is there already */
    };

    /* The corners in pos. */
    enum CORNER
    {
        LEFT_TOP = 0,
        RIGHT_TOP = 1,
        LEFT_BOTTOM = 2,
        RIGHT_BOTTOM = 3
    };

    cIdObject();
    cIdObject(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot); /* takes none of them over */
    void SetPriority(int priority);
    void SetPriorityNoCheck(int priority);
    int IsUnderUse() const;
    int IsDraw() const;
    void DrawOn();
    void DrawOff();
    void hide();
    void resume();
    void Init();
    void SetSquareRect(f32 left, f32 top, f32 right, f32 bottom);
    void SetSquareRect(const f32 *rect);
    void SetCenterXYWH(u32 center);
    void SetSquareXYWH(const f32 *xywh);
    void SetRect(f32 *leftTop, f32 *rightTop, f32 *leftBottom, f32 *rightBottom);
    void SetRectZUse(f32 *leftTop, f32 *rightTop, f32 *leftBottom, f32 *rightBottom);
    void SetTrans(f32 *trans);
    void SetRot(f32 angle);
    void SetRotation(f32 *rot);
    void SetAddXL(f32 add);
    void SetAddXR(f32 add);
    void SetAddYT(f32 add);
    void SetAddYB(f32 add);
    void SetRgba(f32 *rgba);
    void GetRgba(f32 *rgba);
    void SetAlpha(f32 alpha);
    f32 GetAlpha();
    void SetBlendType(int blendType);
    void set(const f32 *rect, const f32 *rgba, const f32 *rot, int priority, u32 center, int blendType);
    void set_XYWH(const f32 *xywh, const f32 *rgba, const f32 *rot, int priority, u32 center, int blendType);
    void set_XYWH_rapid(const f32 *xywh, const f32 *rgba, const f32 *rot, int priority, u32 center, int blendType);
    void get(f32 *rect, f32 *rgba, f32 *rot, int *priority, u32 *center, int *blendType) const;
    void get_XYWH(f32 *xywh, f32 *rgba, f32 *rot, int *priority, u32 *center, int *blendType) const;
    void get_global(f32 *rect, f32 *rgba, f32 *rot, int *priority, u32 *center, int *blendType) const;
    void get_XYWH_global(f32 *xywh, f32 *rgba, f32 *rot, int *priority, u32 *center, int *blendType) const;
    void setParent(cIdObject *parent);
    void getParent(cIdObject **parent);
    void update();

    virtual ~cIdObject() {}
    virtual void PrepareUse();
    virtual void Reset();
    /* Writes its packet to packet and returns the size in bytes, 0 when it does not fit in front of end. */
    virtual int Trans(u32 *packet, u32 *end) = 0;
    /* Puts the packet into the chain. */
    virtual int SetOT() = 0;
    virtual void getPoly(PolyData *data) const = 0;
    virtual void setPoly(const PolyData *data) = 0;

    int GetKind() { return kind; }
    int GetPriority() { return priority; }
    void DrawZOff() { z = 65535.0f; }
    f32 DrawZOn(f32 z_) { return z = z_; }
    void SetZTest(int zTest_) { zTest = zTest_; }
    void ZWriteOn() { zMask = 0; }
    void ZWriteOff() { zMask = 1; }
    void SetOTType(int otType_) { otType = otType_; }
    int GetOTType() { return otType; }
    int IsDmaMemory() { return dmaMemory; }
    void DmaMemoryOK() { dmaMemory = 1; }
    void DmaMemoryNone() { dmaMemory = 0; }
    bool isUpdate_XYWH() { return (updateFlag & UPDATE_XYWH) != 0; }
    bool isUpdate_RGBA() { return (updateFlag & UPDATE_RGBA) != 0; }
    bool isUpdate_ROT() { return (updateFlag & UPDATE_ROT) != 0; }
    bool isUpdate_UV() { return (updateFlag & UPDATE_UV) != 0; }
    bool isUpdate_RGBA_EX() { return (updateFlag & UPDATE_RGBA_EX) != 0; }
    u16 getUpdateFlag() { return updateFlag; }
    u16 addUpdateFlag(u16 flag) { return updateFlag |= flag; }
    u16 subUpdateFlag(u16 flag) { return updateFlag &= ~flag; }
    u16 setUpdateFlag(u16 flag) { return updateFlag = flag; }

    VEC pos[4];       /* 0x00: CORNER; on a screen of 512 x 448 */
    VEC rgba;         /* 0x40: 128 = the colour as it is */
    VEC rot;          /* 0x50 */
    int underUse;     /* 0x60: lent out by cIdDrawManager */
    int draw;         /* 0x64 */
    int drawKeep;     /* 0x68: draw as it was before hide() */
    int dmaMemory;    /* 0x6C: there is room for its packet */
    int blendType;    /* 0x70: BLEND */
    u64 alpha;        /* 0x78: the GS register ALPHA for it */
    int priority;     /* 0x80: 1 (in front) to 31 (behind) */
    f32 z;            /* 0x84: for the corners that are set next; 65535 is in front of everything */
    int zTest;        /* 0x88: Z_TEST_..., as the GS register TEST has it */
    int zMask;        /* 0x8C: 1 = leaves the Z buffer as it is */
    u32 *packet;      /* 0x90: 0 = nothing to draw */
    u32 center;       /* 0x94: CENTER */
    u16 updateFlag;   /* 0x98: UPDATE_FLAG */
    s8 kind;          /* 0x9A: KIND */
    int otType;       /* 0x9C: OT_TYPE */
    cIdObject *parent; /* 0xA0: pos is seen from its place */
    /* 0xA4: virtual table */
    /* size 0xB0 */
};

/* A texture that is sent anew for each picture. */
class RTItem
{
public:
    RTItem()
    {
        vinfoNo = VINFO_NO_NONE;
        file = NULL;
        isShared = 0;
    }
    ~RTItem()
    {
        unloadTex();
        isShared = 0;
    }
    int loadTex(const char *name);
    int loadTex(int fileNo);
    int loadTex(void *file);
    void unloadTex();

    u32 vinfoNo;  /* 0x0: VINFO_NO_NONE */
    void *file;   /* 0x4 */
    int isShared; /* 0x8: file belongs to someone else, unloadTex() leaves it alone */
};

/* The textures of one screen. The pictures know them by a number that counts from 0; here is their place in Vinfo. */
class cTexManager
{
public:
    cTexManager();
    ~cTexManager();
    void init(u16 max);
    void release();
    void releaseRTTex();
    void clear();
    int registTexure(const char *name, u32 texNo, int vramKind);
    int registTexureTM2(const char *name, u32 texNo, int vramKind);
    int registTexureT32(const char *name, u32 texNo, int vramKind, bool flag);
    int registTexure(int fileNo, u32 texNo, int vramKind);
    int registTexure(void *file, u32 texNo, int vramKind);
    int registTexureRealTimeSend(const char *name, int vramKind);
    int registTexureRealTimeSend(int fileNo, int vramKind);
    int registTexureRealTimeSend(void *file, u32 fileNo, int vramKind);
    u32 getVinfoNo(u32 texNo);
    u32 getVinfoNoExist(u32 no, u32 *texNo);
    int getRegistNum();

    u32 *vinfoNo;    /* 0x00: max of them */
    u16 max;         /* 0x04 */
    s16 registNum;   /* 0x06 */
    int lastFileNo;  /* 0x08: of the texture that came last, as Vinfo knows it; -1 = it came without a number */
    RTItem realTimeTex; /* 0x0C */
    /* size 0x18 */
};

/* The file of a screen (.id): its pictures and a list of its textures. The textures themselves are in the .pack behind it. */
struct ID_FILE
{
    u8 field_0x00[8]; /* 0x00: not used by any function */
    u32 texHeader;  /* 0x08: offsets of the four parts */
    u32 texData;    /* 0x0C */
    u32 polyHeader; /* 0x10 */
    u32 polyData;   /* 0x14 */
};

struct ID_TEX_HEADER
{
    u32 num;
};

struct ID_TEX_DATA
{
    u32 fileNo;   /* 0x00: counted from FILE_ID_TEX */
    int vramKind; /* 0x04 */
    u32 field_0x08[2]; /* 0x08: not used by any function */
    /* size 0x10 */
};

struct ID_POLY_HEADER
{
    u32 num;
};

/* Sorted by id. */
struct ID_POLY_DATA
{
    u16 id;        /* 0x00 */
    PolyData poly; /* 0x10 */
    /* size 0xA0 */
};

/* A file of a screen in the memory. */
class cLoadID
{
public:
    enum
    {
        NO_LOAD_MAX = 16
    };

    /* A texture that settingTexManager() leaves out: the screen puts another one into its place. */
    struct NO_LOAD_TEX
    {
        NO_LOAD_TEX() { vinfoNo = VINFO_NO_NONE; }

        ID_TEX_DATA data; /* 0x00 */
        u32 texNo;        /* 0x10 */
        u32 vinfoNo;      /* 0x14: stays VINFO_NO_NONE; nothing reads it */
        /* size 0x18 */
    };

    cLoadID();
    ~cLoadID();
    void set(void *file);
    int load(u32 fileNo);
    void unload();
    ID_FILE *getHeader() const;
    ID_TEX_HEADER *getTexHeader() const;
    ID_POLY_HEADER *getPolyHeader() const;
    ID_TEX_DATA *getTexData(u32 no) const;
    int setNoLoadTexture(u32 fileNo);
    /* Loads newFileNo in place of fileNo. */
    int loadReplaceTexture(u32 fileNo, u32 newFileNo, cTexManager *texManager);
    NO_LOAD_TEX *searchNoLoadFilecode(u32 fileNo);
    /* Loads the textures. toRoomHeap: as cLoadPack::load() */
    void settingTexManager(cTexManager *texManager, bool toRoomHeap);
    ID_POLY_DATA *getPolyData(u32 no) const;
    ID_POLY_DATA *getPolyDataID(u32 id) const;

    NO_LOAD_TEX noLoad[NO_LOAD_MAX]; /* 0x000 */
    u32 noLoadNum;                   /* 0x180 */
    int isLoaded;                    /* 0x184: 1 = file is to be freed */
    void *file;                      /* 0x188 */
    ID_FILE *header;                 /* 0x18C */
    ID_TEX_HEADER *texHeader;        /* 0x190 */
    ID_TEX_DATA *texData;            /* 0x194 */
    ID_POLY_HEADER *polyHeader;      /* 0x198 */
    ID_POLY_DATA *polyData;          /* 0x19C */
    u32 packNo;                      /* 0x1A0: the file with the textures */
    /* size 0x1A4 */
};

#endif
