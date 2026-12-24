typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32; typedef float f32;
typedef unsigned long u64;
struct vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct PolyData;
class cIdObject { public:
  u8 pad0[0x60]; s32 a60, a64, a68; u8 p6c[0x1c]; s32 a88, a8c, a90; u8 p94[4]; u16 kind; u8 type; s32 a9c; s32 aa0;
  cIdObject(); void Init(); void PrepareUse(); void resume(); void update();
  virtual ~cIdObject(); };
void cIdObject::PrepareUse() { Init(); a8c = 1; a88 = 2; a90 = 0; a60 = 1; a64 = 1; a68 = 1; a9c = 0; }
class cCockpit_EnemyInfo { public: u8 p[0x660]; cIdObject *o[5]; void show(); };
void cCockpit_EnemyInfo::show() { o[0]->resume(); o[1]->resume(); o[2]->resume(); o[3]->resume(); o[4]->resume(); }
class cFILTER { public: u8 p[0x10108]; u32 *pkt; u32 adr; u16 fbw; u16 x; u32 y; u64 tag; void gif_tag_end(); };
class cPl; class cEm35 { public: void setUmaNoriquick(cPl *); };
class cPl { public: u8 p0[0x555]; u8 r1, r2; u8 p557[0x6fc-0x557]; cEm35 *uma; u8 p700[0x7b8-0x700]; u32 flg; void umaQuickStart(); };
void cPl::umaQuickStart() { if (uma) { uma->setUmaNoriquick(this); r1 = 0x36; r2 = 0; flg |= 0x80; } }
class cMemory { public: enum HEAP_KIND { K0, K14 = 14, KMAX = 0x7fffffff };
  void freeHeap(void *, HEAP_KIND, u32, char *, int); void resetUserHeap(HEAP_KIND, u32); };
extern cMemory Memory;
void *FileReadAlloc(int, cMemory::HEAP_KIND, u32 *);
class cLoadID { public: u8 p[0x184]; s32 loaded; void *ptr; u8 q[0x1a0-0x18c]; u32 no; int load(u32); void unload(); void set(void *); };
int cLoadID::load(u32 n) { unload(); ptr = FileReadAlloc(n, cMemory::K14, 0); if (!ptr) return 0; set(ptr); loaded = 1; no = n + 1; return 1; }
class cLoadPack { public: u32 a0; u32 a4; void *a8; u32 ac; u32 a10; void release(); };
void cLoadPack::release() { if (a4 == 1) { if (a8) Memory.resetUserHeap(cMemory::K0, 1); } else if (a8) Memory.freeHeap(a8, cMemory::K14, 0, "D:/muhon/prog/newDelete.cpp", 0xec); a0 = -1; a4 = 0; a8 = 0; ac = 0; a10 = 0; }
class cActionCtrl { public: u8 p[0x50]; void setAction(u32); u32 getAction(); };
class cCockpit_CinemaScope { public: u8 p[0x174]; cActionCtrl act; u8 q[0x7ac-0x1c4]; f32 a7ac, a7b0, a7b4, a7b8, a7bc; void WhiteOutIN(f32); };
void cCockpit_CinemaScope::WhiteOutIN(f32 t) { act.setAction(1); a7ac = t; a7b0 = 160.0f; a7b4 = 160.0f; a7b8 = 160.0f; a7bc = 128.0f; }
class cDrawNumber { public: u8 p[0x50]; u32 num; void addCalibrate(u32, f32 *, f32 *); void addCalibrateALL(f32 *, f32 *); };
void cDrawNumber::addCalibrateALL(f32 *a, f32 *b) { for (u32 i = 0; i < num; i++) addCalibrate(i, a, b); }
class cEmGroupInfo { public: struct EM_GROUP_INFO { u8 p[0x20]; u32 id; }; u8 p[0x898]; struct U { u8 p[0x84]; struct Em **b, **e; u8 q[0xa0-0x8c]; } *unit;
  EM_GROUP_INFO *getEmGroupInfo_Unique_em_id(u32); void Group_warp_Group(EM_GROUP_INFO *, f32 *); void Group_warp_uniq(u32, f32 *);
  void Event_RootStart_uniq(u32, u32, u8, f32); void Event_RootStart_Unit(u32, u32, u8, f32); void unitDispSet(u32, u32); };
struct Em { struct Mdl *m; }; struct Mdl { u8 p[0x18]; u16 flag; };
void cEmGroupInfo::Group_warp_uniq(u32 id, f32 *pos) { Group_warp_Group(getEmGroupInfo_Unique_em_id(id), pos); }
extern cEmGroupInfo *pEmGroupInfo;
void cEmGroupInfo::Event_RootStart_uniq(u32 id, u32 b, u8 c, f32 d) { Event_RootStart_Unit(pEmGroupInfo->getEmGroupInfo_Unique_em_id(id)->id, b, c, d); }
class cPlx {};
class classPAD_WORK { public: void Pad_act_set(u32, u32); }; extern classPAD_WORK Pad;
class cVib { public: u8 onoff; int getVibOnOff(); void setVibFade(u32, u32, u32, u32); };
void cVib::setVibFade(u32 a, u32 b, u32 c, u32 d) { if (getVibOnOff()) { u32 x = c | 0x6000000; u32 y = a << 16; Pad.Pad_act_set(b << 8 | x, y | d); } }
class cWorldLight { public: u8 p[0xfc]; s32 fogTime, fogOn, fogCnt; u8 dst[4]; u8 src[4]; u8 now[4]; 
 void SetFogCol(u8, u8, u8, int); void LightMatSet(f32 (*)[4], f32 (*)[4], f32 (*)[4], f32 *, f32 *); };
void cWorldLight::SetFogCol(u8 r, u8 g, u8 b, int t) { if (t) { fogTime = t; fogOn = 1; fogCnt = 0; } src[0] = now[0]; src[1] = now[1]; src[2] = now[2]; dst[0] = r; dst[1] = g; dst[2] = b; }
struct ADXT; extern "C" void ADXT_Pause(ADXT *, int);
class cADX { public: enum ADXT_CHANNEL { C0, CM = 0x7fffffff }; struct CH { ADXT *adxt; u8 p[0x3da10 - 4]; } ch[4]; int isAlive(ADXT_CHANNEL); void pauseStream(ADXT_CHANNEL, u32); };
void cADX::pauseStream(ADXT_CHANNEL c, u32 on) { CH *p = &ch[c]; if (isAlive(c)) { if (on == 1) ADXT_Pause(p->adxt, 1); else ADXT_Pause(p->adxt, 0); } }
class cAsyncLoadRTManager {};
class cScroll { public: u8 p[0x3884]; s32 *tbl[8]; s32 cur; int CheckClipData(int, int); };
int cScroll::CheckClipData(int a, int b) { if (cur == -1 || cur >= 8) return 0; s32 *p = tbl[cur]; if (!p) return 0; int n = *p; int r = 0; s32 *q = p + 1; for (int i = 0; i < n; i++, q += 2) { if (a == q[0] && b == q[1]) { r = 1; break; } } return r; }
class cMotion2 { public: enum MOTION_HALF { M0, M1, MX = 0x7fffffff }; u8 p[0xe8]; u32 flg; int moveMotion_normal(MOTION_HALF); int moveMotion_reverse(MOTION_HALF); int moveMotion(); };
int cMotion2::moveMotion() { int r; if (!(flg & 2)) r = moveMotion_normal(M0); else r = moveMotion_reverse(M0); if (!(flg & 2)) moveMotion_normal(M1); else moveMotion_reverse(M1); return r; }
class cIdPoly4F { public: u8 p[0x100]; void setPoly(const PolyData *); };
class cComboEffectItem { public: u8 p[0x10]; cActionCtrl act; u8 q[0x320-0x60]; void update(); };
