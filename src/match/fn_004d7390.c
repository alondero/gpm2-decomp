// MATCH: exact
// Oracle function at virtual address 0x004d7390. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0040bd30(char param_1);
int FUN_004de500(int param_1,int param_2);
undefined4 FUN_004e4810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();
int strcpy();

void FUN_004d7390(void)

{
  int iVar1;
  int local_134;
  int ii;
  int vv;
  int ff;
  int ss;
  int cc;
  int cccc;
  char local_130 [300];
  
  local_134 = 1;
  FUN_0040bd30(0x1d);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x92c,&DAT_006e8a00,0xff);
  iVar1 = (int)&DAT_006e8a00;
  LoadStringA(DAT_006f7348,0x3b3a,&DAT_006dace0,0xff);
  ii = (int)&DAT_006dace0;
  FUN_004e4810(ii,iVar1,0x5f,0x38);
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x92a,&DAT_006dace0,0xff);
  ff = (int)&DAT_006dace0;
  FUN_004039a0(ff,0x5f,0x4b,0);
  DAT_006dd4f8 = 0xb;
  for (; local_134 < 0xf; local_134 = local_134 + 1) {
    cccc = FUN_004de500((int)DAT_006dc7e0,local_134);
    if (cccc == 0) {
      LoadStringA(DAT_006f7348,0x9f6,&DAT_006dace0,0xff);
      vv = (int)&DAT_006dace0;
      strcpy(local_130,vv);
    }
    else {
      LoadStringA(DAT_006f7348,0x9f7,&DAT_006dace0,0xff);
      cc = (int)&DAT_006dace0;
      sprintf(local_130,cc,cccc);
    }
    LoadStringA(DAT_006f7348,local_134 + 0x77,&DAT_006dace0,0xff);
    ss = (int)&DAT_006dace0;
    FUN_004039a0(ss,0x5f,local_134 * 0x10 + 0x50,0);
    FUN_004039a0(local_130,0x14a,local_134 * 0x10 + 0x50,0);
  }
}
