// MATCH: exact
// Oracle function at virtual address 0x0043e1b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_007170c0;
extern unsigned char DAT_007170c4;
extern unsigned char DAT_007170cc;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int sprintf();
int strcpy();

void FUN_0043e1b0(void)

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
    int dead;
    char text[12];
  } f;

  f.loop = 0;
  f.dead = 1;
  FUN_0040bd30(99);
  FUN_00411340(0);
  LoadStringA(DAT_006f7348,0x1195,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_00406de0(f.cache1,0x17,0xf2,0,0xdc);
  LoadStringA(DAT_006f7348,0x1196,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_00406de0(f.cache2,0x17,0x23,0,0xdc);
  LoadStringA(DAT_006f7348,0x1197,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_00406de0(f.cache3,0x49,0x23,0,0xdc);
  LoadStringA(DAT_006f7348,0x1198,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_00406de0(f.cache4,0xba,0x23,0,0xdc);
  LoadStringA(DAT_006f7348,0x1199,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  FUN_00406de0(f.cache5,0xea,0x23,0,0xdc);
  for (; f.loop < 10; f.loop = f.loop + 1) {
    if (f.loop == 9) {
      strcpy(f.text,&DAT_007170c0);
    }
    else {
      sprintf(f.text,&DAT_007170c4,f.loop + 1);
    }
    FUN_00406de0(f.text,0x1e,f.loop * 0x12 + 0x38,0,0xdc);
    sprintf(f.text,&DAT_007170cc,f.loop + 0xb);
    FUN_00406de0(f.text,0xc1,f.loop * 0x12 + 0x38,0,0xdc);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x119a,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,0x28,0x139,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x3b0e,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,0x28,0x15d,0);
}
