// MATCH: exact
// Oracle function at virtual address 0x004c1130. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb5a;
extern unsigned char DAT_0069eb5b;
extern unsigned char DAT_0069ee9c;
extern unsigned char DAT_0069eeb4;
extern unsigned char DAT_0069eecc;
extern unsigned char DAT_0069f132;
extern unsigned char DAT_0069f136;
extern unsigned char DAT_0069f13a;
extern unsigned char DAT_0069f13e;
extern unsigned char DAT_0069f142;
extern unsigned char DAT_0069f146;
extern unsigned char DAT_0069f14a;
extern unsigned char DAT_0069f14e;
extern unsigned char DAT_0069f152;
extern unsigned char DAT_0069f156;
extern unsigned char DAT_0069f157;
extern unsigned char DAT_0069f158;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006b3d4c;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_004c1580(int param_1);
undefined4 FUN_004d14f0(int param_1);

void FUN_004c1130(unsigned int param_1)

{
  int pp;
  int mm;
  int jj;
  
  pp = FUN_00441710(param_1);
  jj = 0;
  mm = FUN_004c1580(pp);
  *(int *)(&DAT_0069f132 + param_1 * 0xe78) =
       (*(short *)(&DAT_0069eecc + param_1 * 0xe78) * mm) / 100;
  *(int *)(&DAT_0069f136 + param_1 * 0xe78) =
       ((100 - *(short *)(&DAT_0069eecc + param_1 * 0xe78)) * mm) / 100;
  *(undefined4 *)(&DAT_0069f13a + param_1 * 0xe78) =
       *(undefined4 *)(&DAT_0069f136 + param_1 * 0xe78);
  pp = FUN_00441650(param_1);
  if ((pp < 0) || (pp >= 0x20)) {
    pp = 0;
  }
  for (mm = 0, jj = 0; jj < 5; jj = jj + 1) {
    mm = mm + (int)*(short *)(&DAT_006b3d4c + pp * 0x4c + jj * 2) *
              (jj + 1) * 0x14;
  }
  if ((&DAT_0069eb5a)[param_1 * 0xe78] == '') {
    mm = mm * 3;
    mm = mm >> 1;
  }
  *(int *)(&DAT_0069f13e + param_1 * 0xe78) =
       (*(short *)(&DAT_0069ee9c + param_1 * 0xe78) * mm) / 100;
  *(int *)(&DAT_0069f142 + param_1 * 0xe78) =
       ((100 - *(short *)(&DAT_0069ee9c + param_1 * 0xe78)) * mm) / 100;
  *(undefined4 *)(&DAT_0069f146 + param_1 * 0xe78) =
       *(undefined4 *)(&DAT_0069f142 + param_1 * 0xe78);
  pp = FUN_004416b0(param_1);
  if ((pp < 0) || (pp >= 0x20)) {
    pp = 0;
  }
  for (mm = 0, jj = 0; jj < 5; jj = jj + 1) {
    mm = mm + (int)*(short *)(&DAT_006ac4fc + pp * 0x4c + jj * 2) *
              (jj + 1) * 0x14;
  }
  if ((&DAT_0069eb5b)[param_1 * 0xe78] == '') {
    mm = mm * 3;
    mm = mm >> 1;
  }
  if (FUN_004d14f0(param_1) != 0) {
    mm = mm * 0x6e;
    mm = mm / 100;
  }
  *(int *)(&DAT_0069f14a + param_1 * 0xe78) =
       (*(short *)(&DAT_0069eeb4 + param_1 * 0xe78) * mm) / 100;
  *(int *)(&DAT_0069f14e + param_1 * 0xe78) =
       ((100 - *(short *)(&DAT_0069eeb4 + param_1 * 0xe78)) * mm) / 100;
  *(undefined4 *)(&DAT_0069f152 + param_1 * 0xe78) =
       *(undefined4 *)(&DAT_0069f14e + param_1 * 0xe78);
  (&DAT_0069f156)[param_1 * 0xe78] = 0;
  (&DAT_0069f157)[param_1 * 0xe78] = 0;
  (&DAT_0069f158)[param_1 * 0xe78] = 0;

}
