// MATCH: exact
// Oracle function at virtual address 0x0043e580. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned char byte;
typedef unsigned int uint3;
typedef int int3;
typedef double undefined8;
typedef double longlong;
typedef double ulonglong;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef double float10;
typedef char bool;
typedef int code();
#define true 1
#define false 0
#define CONCAT11(a, b) ((unsigned short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (unsigned short)(b))
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffffff))
#define CONCAT21(a, b) (((unsigned int)(unsigned short)(a) << 8) | (unsigned char)(b))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (unsigned short)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069f61e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb50;
extern unsigned char DAT_006adb89;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_007170d8;
extern unsigned char DAT_007170dc;
extern unsigned char DAT_007170e0;
extern unsigned char DAT_007170e4;
extern unsigned char DAT_007170e8;
extern unsigned char DAT_007170ec;
extern unsigned char DAT_007170f0;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
undefined * FUN_004087b0(int param_1);
int FUN_0043e940(void);
int FUN_0043ecc0(void);
int FUN_00449fb0(byte param_1);
int FUN_0046f4f0();
int sprintf();

void FUN_0043e580(void)

{
  struct {
    int cache3;
    int cache2;
    int cache1;
    int loop;
    int y;
    char text[72];
    int x2;
    int x1;
  } f;
  
  f.x1 = 0x82;
  f.x2 = 0x159;
  f.y = 0x32;
  LoadStringA(DAT_006f7348,0x11b2,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  sprintf(f.text,f.cache1,FUN_004087b0(DAT_0069c998));
  FUN_00405b30(f.text,0x220,0x140,8,FUN_0043e940,FUN_0043ecc0);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (f.loop = 0; f.loop < 6; f.loop = f.loop + 1) {
    FUN_00405f00(1,&DAT_007170d8,f.x1,f.y,2,0,0xe,0,0x10);
    FUN_00405f00(2,&DAT_007170dc,f.x1 + 100,f.y,2,0,0xe,0,8);
    f.y = f.y + 0x14;
  }
  f.y = 0x32;
  for (f.loop = 0; f.loop < 6; f.loop = f.loop + 1) {
    FUN_00405f00(1,&DAT_007170e0,f.x2,f.y,2,0,0xe,0,0x10);
    FUN_00405f00(2,&DAT_007170e4,f.x2 + 100,f.y,2,0,0xe,0,8);
    f.y = f.y + 0x14;
  }
  FUN_00405f00(0,(&PTR_s_Brazil_0071e800)[(byte)(&DAT_006adb89)[DAT_0069c998 * 0xae]],0x81,0xd1,4,0,
               0,0,0);
  FUN_0046f4f0(0x158,0xb1,0x1ec,0xc2,0,0x13,FUN_004087b0(DAT_0069c998),8);
  sprintf(f.text,&DAT_007170e8,
          (uint)(byte)((byte (*)[0xe78])&DAT_0069f61e)[(uint)(byte)(&DAT_006adb21)[DAT_0069c998 * 0xae]][((uint)(byte)(&DAT_006adb22)[DAT_0069c998 * 0xae] + 0)]);
  FUN_0046f4f0(0x83,0xb3,0xf9,0xc3,0,2,f.text,0);
  sprintf(f.text,&DAT_007170ec,(uint)(byte)(&DAT_006adb2a)[DAT_0069c998 * 0xae]);
  FUN_0046f4f0(0x158,0xd1,0x1ec,0xe2,0,2,f.text,0);
  FUN_00405f00(0,&DAT_007170f0,0x1d8,0xeb,1,0,0,
               ((((&DAT_006adb50)[DAT_0069c998 * 0xae] == 0) ? -1 : 0) & 0xfffffffe) + 0x5b,0x8000);
  LoadStringA(DAT_006f7348,0x3ae5,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache2,0,0,2,0x6e,1,0,0x4100);
  LoadStringA(DAT_006f7348,0x3ae6,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache3,0xf1,0,2,0x6e,1,0,0x5000);
  FUN_00406770(0);
}
