// MATCH: exact
// Oracle function at virtual address 0x0046f600. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern unsigned int DAT_0068039c;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f8c;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
extern unsigned char DAT_00692fa8;
extern unsigned int DAT_0071760c;
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0046f3a0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int strcpy();

void FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6,
                 char *param_7,undefined4 param_8)

{
  FUN_0044e800(0,param_1,param_2,param_3 - param_1,param_4 - param_2);
  strcpy(&DAT_00690a10 + (DAT_0071760c - 1) * 50,param_7);
  *(undefined4 *)(&DAT_00692f70 + (DAT_0071760c + -1) * 0x40) = 3;
  *(undefined4 *)(&DAT_00692f8c + (DAT_0071760c + -1) * 0x40) = param_6;
  *(undefined4 *)(&DAT_00692f90 + (DAT_0071760c + -1) * 0x40) = param_8;
  *(int *)(&DAT_00692fa8 + (DAT_0071760c + -1) * 0x40) = param_3;
  if (param_5 == 0) {
    *(int *)(&DAT_00692f94 + (DAT_0071760c + -1) * 0x40) = param_2 + 2;
  }
  else {
    *(int *)(&DAT_00692f94 + (DAT_0071760c + -1) * 0x40) = param_5;
  }
  FUN_0046f3a0(DAT_0071760c + -1,param_6,param_7,param_8);
  DAT_0068039c = 0;
}
