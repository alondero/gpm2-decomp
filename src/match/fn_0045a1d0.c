// MATCH: exact
// Oracle function at virtual address 0x0045a1d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern short DAT_00645d02;
extern short DAT_0069cefa;
extern char DAT_006b47f4;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s________00717960[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00459eb0(int param_1,int param_2);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_0045a1d0(unsigned int param_1,int param_2,int param_3,int param_4,int param_5)

{
  char pp [32];
  char *mm;
  char *jj;
  char *ww;
  char *tt;
  
  *(undefined2 *)(&DAT_006b47f4 + param_2 * 0x90 + param_1 * 0x1b0) = FUN_00459eb0(param_1,param_2);
  FUN_0049d850(param_3,param_4,0x8f,0x2d);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1a4a,&DAT_006dace0,0xff);
  mm = &DAT_006dace0;
  FUN_004039a0(mm,param_3 + 5,param_4 + 5,0);
  LoadStringA(DAT_006f7348,0x1a4b,&DAT_006dace0,0xff);
  jj = &DAT_006dace0;
  FUN_004039a0(jj,param_3 + 5,param_4 + 0x19,0);
  DAT_006dd4f8 = 0xb;
  if (DAT_00645d02 == 6) {
    sprintf(pp,s________00717960);
  }
  else {
    LoadStringA(DAT_006f7348,0x385,&DAT_006dace0,0xff);
    ww = &DAT_006dace0;
    sprintf(pp,ww,(int)*(short *)(&DAT_006b47f4 + param_2 * 0x90 + param_1 * 0x1b0)
           );
  }
  FUN_004039a0(pp,param_3 + 100,param_4 + 5,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x385,&DAT_006dace0,0xff);
  tt = &DAT_006dace0;
  sprintf(pp,tt,(int)DAT_0069cefa);
  FUN_004039a0(pp,param_3 + 100,param_4 + 0x19,0);
  if (param_5 != 0) {
    FUN_0044d6a0(param_3 + -1,param_4 + -1,0x90,0x2e);
  }
}
