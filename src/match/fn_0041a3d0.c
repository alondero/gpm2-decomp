// MATCH: exact
// Oracle function at virtual address 0x0041a3d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

int FUN_0041a3d0(unsigned int param_1,undefined4 param_2)

{
  int local_10;
  int local_8;
  int local_c;
  
  switch(param_2) {
  case 4:
    local_8 = FUN_00441650(param_1);
    local_c = *(int *)(&DAT_006b3d34 + local_8 * 0x4c);
    break;
  case 5:
    local_8 = FUN_004416b0(param_1);
    local_c = *(int *)(&(byte)DAT_006ac4e4 + local_8 * 0x4c);
    break;
  case 6:
    local_8 = FUN_00441710(param_1);
    local_c = *(int *)(&DAT_006ad154 + local_8 * 0x4c);
    break;
  case 7:
    local_8 = FUN_00441770(param_1);
    local_c = *(int *)(&DAT_0069d244 + local_8 * 0x4e);
    break;
  }
  for (local_10 = 0; local_10 < 5; local_10 = 1 + local_10) {
    switch(param_2) {
    case 4:
      local_c = local_c + (int)*(short *)(&DAT_006b3d4c + local_10 * 2 + local_8 * 0x4c) *
                          *(int *)(&DAT_006b3d56 + local_10 * 4 + local_8 * 0x4c);
      break;
    case 5:
      local_c = local_c + (int)*(short *)(&(byte)DAT_006ac4fc + local_10 * 2 + local_8 * 0x4c) *
                          *(int *)(&DAT_006ac506 + local_10 * 4 + local_8 * 0x4c);
      break;
    case 6:
      local_c = local_c + (int)*(short *)(&DAT_006ad16c + local_10 * 2 + local_8 * 0x4c) *
                          *(int *)(&DAT_006ad176 + local_10 * 4 + local_8 * 0x4c);
      break;
    case 7:
      local_c = local_c + (int)*(short *)(&DAT_0069d25e + local_10 * 2 + local_8 * 0x4e) *
                          *(int *)(&DAT_0069d268 + local_10 * 4 + local_8 * 0x4e);
      break;
    }
  }
  return local_c;
}
