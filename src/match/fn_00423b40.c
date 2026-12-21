// MATCH: exact
// Oracle function at virtual address 0x00423b40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d254;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069f2b5;
extern unsigned char DAT_0069f2d6;
extern unsigned char DAT_0069f2f7;
extern unsigned char DAT_0069f318;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;
int FUN_004244a0(undefined4 param_1,int param_2);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

void FUN_00423b40(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6,undefined4 param_7)

{
  struct {
    int local_18;
    int cached;
    int uVar1;
    int iVar3;
    undefined4 uVar2;
  } frame;
  
  frame.iVar3 = FUN_00441650(param_3);
  frame.cached = (char)(&DAT_006b3d31)[param_2 * 0x4c];
  switch(param_1) {
  case 4:
    (&DAT_006b3d32)[frame.iVar3 * 0x4c] = (&DAT_006b3d31)[frame.iVar3 * 0x4c];
    (&DAT_006b3d32)[param_2 * 0x4c] = (&DAT_006b3d31)[param_2 * 0x4c];
    *(undefined4 *)(&DAT_006b3d38 + frame.iVar3 * 0x4c) = 1;
    (&DAT_006b3d31)[frame.iVar3 * 0x4c] = (&DAT_006b3d31)[param_2 * 0x4c];
    (&DAT_006b3d31)[param_2 * 0x4c] = (undefined1)param_3;
    *(undefined4 *)(&DAT_006b3d34 + param_2 * 0x4c) = param_4;
    *(undefined4 *)(&DAT_006b3d38 + param_2 * 0x4c) = param_5;
    (&DAT_006b3d3c)[param_2 * 0x4c] = (undefined1)param_5;
    *(undefined4 *)(&DAT_006b3d44 + param_2 * 0x4c) = param_6;
    *(undefined4 *)(&DAT_006b3d48 + param_2 * 0x4c) = param_7;
    for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
      frame.uVar1 = *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
      frame.uVar2 = *(undefined4 *)(&DAT_006b3d56 + frame.iVar3 * 0x4c + frame.local_18 * 4);
      *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
           *(short *)(&DAT_006b3d4c + frame.local_18 * 2 + param_2 * 0x4c);
      *(undefined4 *)(&DAT_006b3d56 + frame.iVar3 * 0x4c + frame.local_18 * 4) =
           *(undefined4 *)(&DAT_006b3d56 + frame.local_18 * 4 + param_2 * 0x4c);
      *(short *)(&DAT_006b3d4c + frame.local_18 * 2 + param_2 * 0x4c) = frame.uVar1;
      *(undefined4 *)(&DAT_006b3d56 + frame.local_18 * 4 + param_2 * 0x4c) = frame.uVar2;
    }
    (&DAT_0069f2b5)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
    FUN_004244a0(param_1,frame.iVar3);
    break;
  case 5:
    frame.iVar3 = FUN_004416b0(param_3);
    frame.cached = (char)(&DAT_006ac4e1)[param_2 * 0x4c];
    (&DAT_006ac4e2)[frame.iVar3 * 0x4c] = (&DAT_006ac4e1)[frame.iVar3 * 0x4c];
    (&DAT_006ac4e2)[param_2 * 0x4c] = (&DAT_006ac4e1)[param_2 * 0x4c];
    *(undefined4 *)(&DAT_006ac4e8 + frame.iVar3 * 0x4c) = 1;
    (&DAT_006ac4e1)[frame.iVar3 * 0x4c] = (&DAT_006ac4e1)[param_2 * 0x4c];
    (&DAT_006ac4e1)[param_2 * 0x4c] = (undefined1)param_3;
    *(undefined4 *)(&DAT_006ac4e4 + param_2 * 0x4c) = param_4;
    *(undefined4 *)(&DAT_006ac4e8 + param_2 * 0x4c) = param_5;
    *(undefined4 *)(&DAT_006ac4f4 + param_2 * 0x4c) = param_6;
    *(undefined4 *)(&DAT_006ac4f8 + param_2 * 0x4c) = param_7;
    for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
      frame.uVar1 = *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
      frame.uVar2 = *(undefined4 *)(&DAT_006ac506 + frame.iVar3 * 0x4c + frame.local_18 * 4);
      *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
           *(short *)(&DAT_006ac4fc + frame.local_18 * 2 + param_2 * 0x4c);
      *(undefined4 *)(&DAT_006ac506 + frame.iVar3 * 0x4c + frame.local_18 * 4) =
           *(undefined4 *)(&DAT_006ac506 + frame.local_18 * 4 + param_2 * 0x4c);
      *(short *)(&DAT_006ac4fc + frame.local_18 * 2 + param_2 * 0x4c) = frame.uVar1;
      *(undefined4 *)(&DAT_006ac506 + frame.local_18 * 4 + param_2 * 0x4c) = frame.uVar2;
    }
    (&DAT_0069f2f7)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
    FUN_004244a0(param_1,frame.iVar3);
    break;
  case 6:
    frame.iVar3 = FUN_00441710(param_3);
    frame.cached = (char)(&DAT_006ad151)[param_2 * 0x4c];
    (&DAT_006ad152)[frame.iVar3 * 0x4c] = (&DAT_006ad151)[frame.iVar3 * 0x4c];
    (&DAT_006ad152)[param_2 * 0x4c] = (&DAT_006ad151)[param_2 * 0x4c];
    *(undefined4 *)(&DAT_006ad158 + frame.iVar3 * 0x4c) = 1;
    (&DAT_006ad151)[frame.iVar3 * 0x4c] = (&DAT_006ad151)[param_2 * 0x4c];
    (&DAT_006ad151)[param_2 * 0x4c] = (undefined1)param_3;
    *(undefined4 *)(&DAT_006ad154 + param_2 * 0x4c) = param_4;
    *(undefined4 *)(&DAT_006ad158 + param_2 * 0x4c) = param_5;
    *(undefined4 *)(&DAT_006ad164 + param_2 * 0x4c) = param_6;
    *(undefined4 *)(&DAT_006ad168 + param_2 * 0x4c) = param_7;
    for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
      frame.uVar1 = *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
      frame.uVar2 = *(undefined4 *)(&DAT_006ad176 + frame.iVar3 * 0x4c + frame.local_18 * 4);
      *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
           *(short *)(&DAT_006ad16c + frame.local_18 * 2 + param_2 * 0x4c);
      *(undefined4 *)(&DAT_006ad176 + frame.iVar3 * 0x4c + frame.local_18 * 4) =
           *(undefined4 *)(&DAT_006ad176 + frame.local_18 * 4 + param_2 * 0x4c);
      *(short *)(&DAT_006ad16c + frame.local_18 * 2 + param_2 * 0x4c) = frame.uVar1;
      *(undefined4 *)(&DAT_006ad176 + frame.local_18 * 4 + param_2 * 0x4c) = frame.uVar2;
    }
    (&DAT_0069f2d6)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
    FUN_004244a0(param_1,frame.iVar3);
    break;
  case 7:
    frame.iVar3 = FUN_00441770(param_3);
    frame.cached = (char)(&DAT_0069d241)[param_2 * 0x4e];
    (&DAT_0069d242)[frame.iVar3 * 0x4e] = (&DAT_0069d241)[frame.iVar3 * 0x4e];
    (&DAT_0069d242)[param_2 * 0x4e] = (&DAT_0069d241)[param_2 * 0x4e];
    *(undefined4 *)(&DAT_0069d248 + frame.iVar3 * 0x4e) = 1;
    (&DAT_0069d241)[frame.iVar3 * 0x4e] = (&DAT_0069d241)[param_2 * 0x4e];
    (&DAT_0069d241)[param_2 * 0x4e] = (undefined1)param_3;
    *(undefined4 *)(&DAT_0069d244 + param_2 * 0x4e) = param_4;
    *(undefined4 *)(&DAT_0069d248 + param_2 * 0x4e) = param_5;
    (&DAT_0069d254)[param_2 * 0x4e] = (undefined1)param_6;
    for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
      frame.uVar1 = *(short *)(&DAT_0069d25e + frame.local_18 * 2 + frame.iVar3 * 0x4e);
      frame.uVar2 = *(undefined4 *)(&DAT_0069d268 + frame.local_18 * 4 + frame.iVar3 * 0x4e);
      *(short *)(&DAT_0069d25e + frame.local_18 * 2 + frame.iVar3 * 0x4e) =
           *(short *)(&DAT_0069d25e + frame.local_18 * 2 + param_2 * 0x4e);
      *(undefined4 *)(&DAT_0069d268 + frame.local_18 * 4 + frame.iVar3 * 0x4e) =
           *(undefined4 *)(&DAT_0069d268 + frame.local_18 * 4 + param_2 * 0x4e);
      *(short *)(&DAT_0069d25e + frame.local_18 * 2 + param_2 * 0x4e) = frame.uVar1;
      *(undefined4 *)(&DAT_0069d268 + frame.local_18 * 4 + param_2 * 0x4e) = frame.uVar2;
    }
    (&DAT_0069f318)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
    FUN_004244a0(param_1,frame.iVar3);
    break;
  }
  (&DAT_0069eee4)[(param_1 + -4) * 0x34 + param_3 * 0xe78] = 0x21;
}
