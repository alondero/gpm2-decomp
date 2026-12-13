// MATCH: exact
// Oracle function at virtual address 0x00413280. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern int DAT_0071760c;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_004134c0(void);
int FUN_004148c0(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);

void FUN_00413280(void)

{
  int pp;
  int mm;
  int jj;
  int ww;
  int gg;
  int tt;

  if (DAT_00645d02 == 10) {
    FUN_0044e0e0(FUN_004134c0,FUN_004148c0,FUN_00407550);
  }
  else {
    FUN_0044e0e0(FUN_004134c0,FUN_004148c0,FUN_0040bd00);
  }
  LoadStringA(DAT_006f7348,0x18e2,&DAT_006dace0,0xff);
  pp = (int)&DAT_006dace0;
  FUN_0044e240(0,pp,0x154,0x1a9,3,0x6e,1,0,0);
  LoadStringA(DAT_006f7348,0x18e3,&DAT_006dace0,0xff);
  mm = (int)&DAT_006dace0;
  FUN_0044e240(0,mm,0x1c2,0x1a9,3,0x6c,1,0,0);
  LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
  jj = (int)&DAT_006dace0;
  FUN_0044e240(0,jj,0x230,0x1a9,2,0x6f,1,0,0);
  LoadStringA(DAT_006f7348,0xcb,&DAT_006dace0,0xff);
  gg = (int)&DAT_006dace0;
  FUN_0044e240(0,gg,5,0x183,3,0x31,0,0,0);
  LoadStringA(DAT_006f7348,0xcb,&DAT_006dace0,0xff);
  ww = (int)&DAT_006dace0;
  FUN_0044e240(0,ww,0xdd,0x183,3,0x32,0,0,0);
  LoadStringA(DAT_006f7348,0xcb,&DAT_006dace0,0xff);
  tt = (int)&DAT_006dace0;
  FUN_0044e240(0,tt,0x1b0,0x183,3,0x33,0,0,0);
  if (DAT_006dc7e0 != DAT_006e8b04) {
    FUN_00450010(DAT_0071760c + -3);
    FUN_00450010(DAT_0071760c + -2);
    FUN_00450010(DAT_0071760c + -1);
  }
  FUN_0044ead0(0);
}
