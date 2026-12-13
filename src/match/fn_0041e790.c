// MATCH: exact
// Oracle function at virtual address 0x0041e790. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0053e018;
extern unsigned char DAT_0053e030;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;

void FUN_0041e790(undefined4 param_1,int param_2,int param_3)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
    switch(param_1) {
    case 4:
      if (param_3 == 1) {
        *(int *)(&DAT_0053e018 + local_8 * 4) =
             (int)*(short *)(&DAT_006b3d4c + local_8 * 2 + param_2 * 0x4c);
        *(undefined4 *)(&DAT_0053e030 + local_8 * 4) =
             *(undefined4 *)(&DAT_006b3d56 + local_8 * 4 + param_2 * 0x4c);
      }
      else {
        *(short *)(&DAT_006b3d4c + local_8 * 2 + param_2 * 0x4c) =
             (short)*(undefined4 *)(&DAT_0053e018 + local_8 * 4);
        *(undefined4 *)(&DAT_006b3d56 + local_8 * 4 + param_2 * 0x4c) =
             *(undefined4 *)(&DAT_0053e030 + local_8 * 4);
      }
      break;
    case 5:
      if (param_3 == 1) {
        *(int *)(&DAT_0053e018 + local_8 * 4) =
             (int)*(short *)(&DAT_006ac4fc + local_8 * 2 + param_2 * 0x4c);
        *(undefined4 *)(&DAT_0053e030 + local_8 * 4) =
             *(undefined4 *)(&DAT_006ac506 + local_8 * 4 + param_2 * 0x4c);
      }
      else {
        *(short *)(&DAT_006ac4fc + local_8 * 2 + param_2 * 0x4c) =
             (short)*(undefined4 *)(&DAT_0053e018 + local_8 * 4);
        *(undefined4 *)(&DAT_006ac506 + local_8 * 4 + param_2 * 0x4c) =
             *(undefined4 *)(&DAT_0053e030 + local_8 * 4);
      }
      break;
    case 6:
      if (param_3 == 1) {
        *(int *)(&DAT_0053e018 + local_8 * 4) =
             (int)*(short *)(&DAT_006ad16c + local_8 * 2 + param_2 * 0x4c);
        *(undefined4 *)(&DAT_0053e030 + local_8 * 4) =
             *(undefined4 *)(&DAT_006ad176 + local_8 * 4 + param_2 * 0x4c);
      }
      else {
        *(short *)(&DAT_006ad16c + local_8 * 2 + param_2 * 0x4c) =
             (short)*(undefined4 *)(&DAT_0053e018 + local_8 * 4);
        *(undefined4 *)(&DAT_006ad176 + local_8 * 4 + param_2 * 0x4c) =
             *(undefined4 *)(&DAT_0053e030 + local_8 * 4);
      }
      break;
    case 7:
      if (param_3 == 1) {
        *(int *)(&DAT_0053e018 + local_8 * 4) =
             (int)*(short *)(&DAT_0069d25e + local_8 * 2 + param_2 * 0x4e);
        *(undefined4 *)(&DAT_0053e030 + local_8 * 4) =
             *(undefined4 *)(&DAT_0069d268 + local_8 * 4 + param_2 * 0x4e);
      }
      else {
        *(short *)(&DAT_0069d25e + local_8 * 2 + param_2 * 0x4e) =
             (short)*(undefined4 *)(&DAT_0053e018 + local_8 * 4);
        *(undefined4 *)(&DAT_0069d268 + local_8 * 4 + param_2 * 0x4e) =
             *(undefined4 *)(&DAT_0053e030 + local_8 * 4);
      }
      break;
    }
  }
}
