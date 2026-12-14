// MATCH: exact
// Oracle function at virtual address 0x004442c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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

extern unsigned char DAT_0069eb32;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb59;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00409430(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00411340(int param_1);
int FUN_0044af20(int param_1,int param_2,int param_3,int param_4,int param_5);

void FUN_004442c0(void)

{
  struct {
    int cache7;
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int loop;
    int y;
  } f;

  FUN_00411340(0);
  for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
    f.y = f.loop * 0x12 + 0x57;
    FUN_0044af20(0x20c,f.y - 1,0x11,0x11,1);
    FUN_0044af20(0x1da,f.y - 1,0x11,0x11,1);
    FUN_0044af20(0x23e,f.y - 1,0x11,0x11,1);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1236,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache1,0x23,0x46,0);
  LoadStringA(DAT_006f7348,0x1237,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache2,0xf0,0x46,0);
  LoadStringA(DAT_006f7348,0x1238,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,0x181,0x46,0);
  LoadStringA(DAT_006f7348,0x1239,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache4,0x1d1,0x46,0);
  LoadStringA(DAT_006f7348,0x123a,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache5,0x209,0x46,0);
  LoadStringA(DAT_006f7348,0x123b,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,0x233,0x46,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x123c,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,0x29,0x145,0);
  DAT_006dd4f8 = 0xb;
  for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
    f.y = f.loop * 0x12 + 0x57;
    FUN_00409430((&DAT_0069eb32)[f.loop * 0xe78],0x20d,f.y,0x20,0x20,DAT_006f7344);
    FUN_004091c0((&DAT_0069eb35)[f.loop * 0xe78],0x1db,f.y,0x10,0x10,DAT_006f7344 + 0xa000);
    FUN_004091c0((byte)(&DAT_0069eb3b)[f.loop * 0xe78] + 2,0x23f,f.y,0x10,0x10,DAT_006e8ed0);
    FUN_0044af20(0x181,f.y,0x4f,0x11,1);
    FUN_004039a0((&PTR_s_Brazil_0071e800)[(byte)(&DAT_0069eb59)[f.loop * 0xe78]],0x184,f.y + 1,0);
  }
}
