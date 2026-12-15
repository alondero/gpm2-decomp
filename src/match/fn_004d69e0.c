// MATCH: exact
// Oracle function at virtual address 0x004d69e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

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

extern int DAT_0057b2ea;
extern int DAT_005c9490;
extern char DAT_005c94a0;
extern char DAT_005c94a4;
extern int DAT_00695f00;
int FUN_0044ead0(undefined4 param_1);
int FUN_004d6290(void);
int FUN_004d62f0(void);
int FUN_004d6460(int param_1,int param_2);
int FUN_004d64d0(int param_1,byte param_2);
int FUN_004d6600(void);
int FUN_004d66d0(int param_1,undefined4 param_2);
int FUN_004d6d80(void);
int memcpy();

void FUN_004d69e0(int *param_1)

{
  int value;

  if (*param_1 == 1) {
    param_1 = param_1 + 1;
    value = *param_1;
    param_1 = param_1 + 1;
    FUN_004d6460(value,1);
    *(int *)(&DAT_005c94a0 + value * 0xc) = *param_1;
    param_1 = param_1 + 1;
    *(int *)(&DAT_005c94a4 + value * 0xc) = *param_1;
    param_1 = param_1 + 1;
    for (value = 0; (DAT_0057b2ea + 0) > value; value = value + 1) {
      FUN_004d64d0(value,1);
    }
    FUN_004d6d80();
  }
  else if (*param_1 == 2) {
    param_1 = param_1 + 1;
    DAT_005c9490 = *param_1;
    param_1 = param_1 + 1;
    memcpy(&DAT_005c94a0,param_1,0x30);
    if (DAT_00695f00 == FUN_004d62f0) {
      FUN_0044ead0(0);
    }
    else {
      FUN_004d6290();
    }
  }
  else if (*param_1 == 3) {
    param_1 = param_1 + 1;
    value = *param_1;
    param_1 = param_1 + 1;
    FUN_004d66d0(value,*param_1);
  }
  else if (*param_1 == 4) {
    FUN_004d6600();
  }
}
