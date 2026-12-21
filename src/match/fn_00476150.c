// MATCH: exact
// Oracle function at virtual address 0x00476150. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_006dd4f8;
extern char DAT_00717e3c;
extern char s__d____00717e40[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int sprintf();

void FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7)

{
  int local_28;
  int local_24;
  int local_20;
  char local_1c [20];
  int local_8;
  
  local_8 = (int)DAT_006dd4f8;
  if (param_5 < 0) {
    param_5 = 0;
  }
  if (param_6 < param_5) {
    param_5 = param_6;
  }
  if (param_6 == 0) {
    local_20 = 1;
  }
  else {
    local_20 = (param_5 * param_3) / param_6;
  }
  if ((param_7 & 8) == 0) {
    FUN_00409ad0(param_1,param_2,param_3 + 1,param_4 + 1,0x700);
  }
  if ((param_7 & 0x10) != 0) {
    local_20 = param_3 - local_20;
    for (local_24 = param_3; local_20 <= local_24; local_24 = local_24 + -1) {
      local_28 = 10 - ((local_24 * 100) / param_3) / 10;
      FUN_00405530(param_1 * 1 + local_24,param_2,param_1 * 1 + local_24,param_4 + param_2 + 1,
                   local_28 + 0x17);
    }
  }
  else {
    for (local_24 = 0; local_24 < (local_20 + 0); local_24 = local_24 + 1) {
      local_28 = ((local_24 * 100) / param_3) / 10;
      FUN_00405530(param_1 * 1 + local_24,param_2,param_1 * 1 + local_24,param_4 + param_2 + 1,
                   local_28 + 0x17);
    }
  }
  if ((param_7 & 8) == 0) {
    FUN_00407de0(param_1 + -1,param_2 + -1,param_3 + param_1 + 1,param_4 + param_2 + 1,0xca,10,0);
  }
  DAT_006dd4f8 = 0xb;
  if ((param_7 & 4) == 0) {
    if ((param_7 & 2) != 0) {
      sprintf(local_1c,&DAT_00717e3c,param_5);
    }
    else {
      sprintf(local_1c,s__d____00717e40,param_5);
    }
    if ((param_7 & 1) != 0) {
      FUN_004039a0(local_1c,param_3 + param_1 + 6,param_2,0);
    }
    else {
      FUN_004039a0(local_1c,param_3 + param_1 + 0x3c,param_2,0);
    }
  }
  DAT_006dd4f8 = (undefined1)local_8;
}
