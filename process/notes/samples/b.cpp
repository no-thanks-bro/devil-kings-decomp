typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32; typedef float f32;
extern "C" { int SignalSema(int); int ExitDeleteThread(); int SleepThread(); }
struct TASK { s32 id; s32 p4; s16 stat; s16 wait; s32 pc, p10, p14, p18; void *next; };
extern TASK *pCTask; extern int task_sema;
void Task_chain(void *f) { pCTask->stat = 2; pCTask->next = f; SignalSema(task_sema); ExitDeleteThread(); }
void Task_exit() { pCTask->stat = 16; SignalSema(task_sema); }
void Task_sleep(u8 n) { pCTask->wait = n; pCTask->stat = 1; SignalSema(task_sema); SleepThread(); }
struct cCam { u8 p[0xafc]; f32 dist; }; extern cCam *pCamera;
class cScroll { public: u8 p[0x2c]; f32 near_, far_; void SetClipDistEvent(); };
void cScroll::SetClipDistEvent() { near_ = 600.0f; far_ = 800.0f; pCamera->dist = 350.0f; }
union RND { u32 w; u8 b[4]; }; extern RND rnd_work;
int Rnd() { u32 a = *(u16 *)&rnd_work * 5; rnd_work.w = ((a & 0xff) << 8) + ((a & 0xff00) >> 8); return rnd_work.b[0]; }
void Set_bg_mode(u32, u8, u8, u8);
struct LCUT { u8 p[0xc]; u8 r, g, b; }; struct SYSF { u32 flag; }; extern SYSF Sys;
class cWorldLight { public: struct HD { u8 p[0x10]; s32 ofs[1]; } *head; LCUT *cut; void *lit; void LightCutSet(int); void ResetToInitAmb(); void ResetToInitFog(); };
void cWorldLight::LightCutSet(int n) { LCUT *c = (LCUT *)((u8 *)head + head->ofs[n]); cut = c; lit = (u8 *)c + 0x40; if (!(Sys.flag & 0x400000)) Set_bg_mode(1, c->r, c->g, c->b); ResetToInitAmb(); ResetToInitFog(); }
class cFILTER { public: void BlurEffEnd(); }; extern cFILTER Filter;
class cIdObject { public: u8 p[0xa4]; int q; };
class cIdDrawManager { public: void ReturnIdObject(cIdObject *); }; extern cIdDrawManager *pIdDraw;
struct GF { u32 a, b, c, d, e; s32 f; }; extern GF gf;
class cGame { public: u8 p[0x7280]; cIdObject *load; void loadingDispRelease(); };
void cGame::loadingDispRelease() { gf.a &= ~0x400000; gf.f &= ~0x80; pIdDraw->ReturnIdObject(load); }
/* loops, division, switch, virtual call, rtti */
class cBase { public: s32 a; cBase(); virtual ~cBase(); virtual void v1(); };
class cLoadAsync { public: u8 p[0x1c]; int isEndLoad(); }; struct PolyData;
class cIdStrManager { public: int RegistCharacter(PolyData *, int, int); }; extern cIdStrManager *pIdStr;
class cAsyncLoadRTManager { public: cLoadAsync l[1]; int RegistPoly(int, PolyData *); };
int cAsyncLoadRTManager::RegistPoly(int i, PolyData *p) { return l[i].isEndLoad() ? pIdStr->RegistCharacter(p, i, 0) : 0; }
class cPl09 { public: u8 p[0xd04]; u16 a; u16 b; u16 c; u16 key(int); int cPl09_Keyck_ryuha3_0(); };
