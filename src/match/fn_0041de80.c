// MATCH: partial (masked 85.3%, 30 differ)
// Oracle function at virtual address 0x0041de80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d260;
extern unsigned char DAT_0069d262;
extern unsigned char DAT_0069d264;
extern unsigned char DAT_0069d266;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac4fe;
extern unsigned char DAT_006ac500;
extern unsigned char DAT_006ac502;
extern unsigned char DAT_006ac504;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad16e;
extern unsigned char DAT_006ad170;
extern unsigned char DAT_006ad172;
extern unsigned char DAT_006ad174;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d4e;
extern unsigned char DAT_006b3d50;
extern unsigned char DAT_006b3d52;
extern unsigned char DAT_006b3d54;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

int FUN_0041de80(undefined4 param_1,int param_2)

{
  int iVar1;

  iVar1 = FUN_00441650(param_1);
  switch(param_2) {
  case 4:
    param_2 = (int)*(short *)(&iVar1 + DAT_006b3d4e * 0x4c) +
              (int)*(short *)(&DAT_006b3d50 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006b3d52 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006b3d54 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006b3d4c + iVar1 * 0x4c);
    break;
  case 5:
    iVar1 = FUN_004416b0(param_1);
    param_2 = (int)*(short *)(&DAT_006ac4fe + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ac500 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ac502 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ac504 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ac4fc + iVar1 * 0x4c);
    break;
  case 6:
    iVar1 = FUN_00441710(param_1);
    param_2 = (int)*(short *)(&DAT_006ad16e + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ad170 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ad172 + iVar1 * 0x4c) +
              (int)*(short *)(&DAT_006ad174 + iVar1 * 0x4c) +
              (uint)*(short *)(&DAT_006ad16c + iVar1 * 0x4c);
    break;
  case 7:
    iVar1 = FUN_00441770(param_1);
    param_2 = (int)*(short *)(&DAT_0069d260 + iVar1 * 0x4e) +
              (int)*(short *)(&DAT_0069d262 + iVar1 * 0x4e) +
              (int)*(short *)(&DAT_0069d264 + iVar1 * 0x4e) +
              (int)*(short *)(&DAT_0069d266 + iVar1 * 0x4e) +
              (int)*(short *)(&DAT_0069d25e + iVar1 * 0x4e);
    break;
  }
  return param_2;
}
