// MATCH: partial (masked 93.4%, 10 differ)
// Oracle function at virtual address 0x0041e0c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

int FUN_0041e0c0(undefined4 param_1,int param_2)

{
  struct {
    int local_10;
    int local_c;
    int local_8;
  } s;
  
  s.local_10 = FUN_00441650(param_1);
  s.local_c = 0;
  s.local_8 = 0;
  switch (param_2) {
  case 5:
    s.local_10 = FUN_004416b0(param_1);
    break;
  case 6:
    s.local_10 = FUN_00441710(param_1);
    break;
  case 7:
    s.local_10 = FUN_00441770(param_1);
    break;
  }
  for (; s.local_c < 5; s.local_c = s.local_c + 1) {
    switch(param_2) {
    case 4:
      s.local_8 = s.local_8 + (int)*(short *)(&DAT_006b3d4c + s.local_c * 2 + s.local_10 * 0x4c) *
                          *(int *)(&DAT_006b3d56 + s.local_c * 4 + s.local_10 * 0x4c);
      break;
    case 5:
      s.local_8 = s.local_8 + (int)*(short *)(&DAT_006ac4fc + s.local_c * 2 + s.local_10 * 0x4c) *
                          *(int *)(&DAT_006ac506 + s.local_c * 4 + s.local_10 * 0x4c);
      break;
    case 6:
      s.local_8 = s.local_8 + (int)*(short *)(&DAT_006ad16c + s.local_c * 2 + s.local_10 * 0x4c) *
                          *(int *)(&DAT_006ad176 + s.local_c * 4 + s.local_10 * 0x4c);
      break;
    case 7:
      s.local_8 = s.local_8 + (int)*(short *)(&DAT_0069d25e + s.local_c * 2 + s.local_10 * 0x4e) *
                          *(int *)(&DAT_0069d268 + s.local_c * 4 + s.local_10 * 0x4e);
      break;
    }
  }
  return s.local_8;
}
