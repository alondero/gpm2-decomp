// MATCH: partial
// Oracle function at virtual address 0x004cbb90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069eb3b;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_004cbb90(undefined1 param_1,byte param_2,undefined1 param_3)

{
  int iVar1;
  byte local_3c;
  int *local_38;
  undefined1 local_30;
  int local_2f;
  undefined1 local_2e;
  int aiStack_2c [10];
  
  local_3c = 0;
  if (((&DAT_0069eb3b)[(uint)param_2 * 0xe78] != '\x01') || (param_2 == 0)) {
  }
  else {
    local_30 = param_1;
    local_2f = param_2;
    local_2e = param_3;
    local_38 = (int *)&(*(int *)((char *)&param_1 + 12));
    do {
      iVar1 = *local_38;
      aiStack_2c[local_3c] = iVar1;
      local_3c = local_3c + 1;
      if (iVar1 == -1) break;
      local_38 = local_38 + 1;
    } while (local_3c < 10);
    if (DAT_0057b2ee != 0) {
      FUN_00506c40(0x53,0,param_2,0,&local_30,0x2c);
    }
  }
}
