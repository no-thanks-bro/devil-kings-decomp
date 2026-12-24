typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef float f32;
class cEvBaseX { public: u8 p[0x24]; virtual void Event_Init(); virtual void Event_End(); virtual ~cEvBaseX() {} };
class cEv_StageClear : public cEvBaseX { public: cEv_StageClear() {} virtual ~cEv_StageClear() {} virtual void Event_Init(); virtual void Event_End(); };
void cEv_StageClear::Event_Init() { }
cEvBaseX *mk() { return new cEv_StageClear; }
class cSelect { public: virtual void a(); int x; }; void cSelect::a() {}
class cPl { public: u8 p[0xd04]; u16 trg, b, on; u16 getKey(int); };
class cPl09 : public cPl { public: int cPl09_Keyck_ryuha3_0(); };
int cPl09::cPl09_Keyck_ryuha3_0() { if ((on & getKey(3)) && (trg & 8)) return 1; return 0; }
