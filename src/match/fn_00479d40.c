// MATCH: exact
// Oracle function at virtual address 0x00479d40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

int FUN_0047a060(int param_1,int param_2,int param_3,uint param_4,int param_5);

void FUN_00479d40(undefined4 param_1,undefined4 param_2,int param_3)

{
  uint local_60 [23];
  
  local_60[0x11] = 0;
  local_60[0x12] = 3;
  local_60[0x13] = 4;
  local_60[0x14] = 5;
  local_60[0x15] = 0x14;
  local_60[0x16] = 0x15;
  local_60[0] = 0;
  local_60[1] = 1;
  local_60[2] = 2;
  local_60[3] = 6;
  local_60[4] = 7;
  local_60[5] = 8;
  local_60[6] = 9;
  local_60[7] = 10;
  local_60[8] = 0xb;
  local_60[9] = 0xc;
  local_60[10] = 0xd;
  local_60[0xb] = 0xe;
  local_60[0xc] = 0xf;
  local_60[0xd] = 0x10;
  local_60[0xe] = 0x11;
  local_60[0xf] = 0x12;
  local_60[0x10] = 0x13;
  for (; local_60[0x11] < 5; local_60[0x11] = local_60[0x11] + 1) {
    FUN_0047a060(param_1,param_2,local_60[local_60[0x11] + 0x12],0xffffffff,0);
  }
  if (param_3 != 0) {
    for (local_60[0x11] = 0; local_60[0x11] < 0x11; local_60[0x11] = local_60[0x11] + 1) {
      FUN_0047a060(param_1,param_2,local_60[local_60[0x11]],0xffffffff,0);
    }
  }
}
