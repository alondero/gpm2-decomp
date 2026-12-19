// MATCH: exact
// Oracle function at virtual address 0x005032e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

#pragma pack(push, 1)
typedef struct { unsigned char b[144]; } _copy_144;
typedef struct { unsigned char b[3704]; } _copy_3704;
#pragma pack(pop)
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069df00;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b4780;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

void FUN_005032e0(uint param_1,uint param_2)

{
#pragma pack(push, 1)
  struct {
    int uVar1;
    undefined4 local_f10 [926];
    undefined4 local_98 [36];
    uint local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_8 = FUN_00441650(param_1);
  _f.uVar1 = FUN_00441650(param_2);
  (&DAT_006b3d31)[_f.local_8 * 0x4c] = (undefined1)param_2;
  (&DAT_006b3d31)[_f.uVar1 * 0x4c] = (undefined1)param_1;
  _f.local_8 = FUN_004416b0(param_1);
  _f.uVar1 = FUN_004416b0(param_2);
  (&DAT_006ac4e1)[_f.local_8 * 0x4c] = (undefined1)param_2;
  (&DAT_006ac4e1)[_f.uVar1 * 0x4c] = (undefined1)param_1;
  _f.local_8 = FUN_00441710(param_1);
  _f.uVar1 = FUN_00441710(param_2);
  (&DAT_006ad151)[_f.local_8 * 0x4c] = (undefined1)param_2;
  (&DAT_006ad151)[_f.uVar1 * 0x4c] = (undefined1)param_1;
  _f.local_8 = FUN_00441770(param_1);
  _f.uVar1 = FUN_00441770(param_2);
  (&DAT_0069d241)[_f.local_8 * 0x4e] = (undefined1)param_2;
  (&DAT_0069d241)[_f.uVar1 * 0x4e] = (undefined1)param_1;
  for (_f.local_8 = 0; (int)_f.local_8 < 0x4e; _f.local_8 = _f.local_8 + 1) {
    if ((byte)(&DAT_006adb21)[_f.local_8 * 0xae] == param_1) {
      (&DAT_006adb21)[_f.local_8 * 0xae] = (undefined1)param_2;
    }
    else if ((byte)(&DAT_006adb21)[_f.local_8 * 0xae] == param_2) {
      (&DAT_006adb21)[_f.local_8 * 0xae] = (undefined1)param_1;
    }
  }
  for (_f.local_8 = 0; (int)_f.local_8 < 0x10; _f.local_8 = _f.local_8 + 1) {
    if ((int)(char)(&DAT_0069df00)[_f.local_8 * 0x20] == param_1) {
      (&DAT_0069df00)[_f.local_8 * 0x20] = (undefined1)param_2;
    }
    else if ((int)(char)(&DAT_0069df00)[_f.local_8 * 0x20] == param_2) {
      (&DAT_0069df00)[_f.local_8 * 0x20] = (undefined1)param_1;
    }
  }
  _f.local_8 = (uint)(byte)(&DAT_0069f2a4)[param_2 * 0xe78];
  _f.uVar1 = (&DAT_0069f2a4)[param_1 * 0xe78];
  *(_copy_3704 *)(_f.local_f10) = *(_copy_3704 *)((undefined4 *)(&DAT_0069eb30 + param_1 * 0xe78));
  *(_copy_3704 *)((undefined4 *)(&DAT_0069eb30 + param_1 * 0xe78)) = *(_copy_3704 *)((undefined4 *)(&DAT_0069eb30 + param_2 * 0xe78));
  *(_copy_3704 *)((undefined4 *)(&DAT_0069eb30 + param_2 * 0xe78)) = *(_copy_3704 *)(_f.local_f10);
  (&DAT_0069f2a4)[param_2 * 0xe78] = (undefined1)_f.local_8;
  (&DAT_0069f2a4)[param_1 * 0xe78] = _f.uVar1;
  for (_f.local_8 = 0; (int)_f.local_8 < 3; _f.local_8 = _f.local_8 + 1) {
    *(_copy_144 *)(_f.local_98) = *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_1 * 0x1b0));
    *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_1 * 0x1b0)) = *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_2 * 0x1b0));
    *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_2 * 0x1b0)) = *(_copy_144 *)(_f.local_98);
  }
}
