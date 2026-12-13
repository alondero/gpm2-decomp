// MATCH: exact
// Oracle function at virtual address 0x004cbd90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069cf0c;
extern unsigned char DAT_0069df02;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb3e;
extern unsigned char DAT_0069eb3f;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb4a;
extern unsigned char DAT_0069eb4b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069eb51;
extern unsigned char DAT_0069eb52;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f970;
extern unsigned char DAT_0069f971;
extern unsigned char DAT_006adb1e;
int FUN_004c3c40(undefined1 param_1,byte param_2,undefined1 param_3);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
int FUN_004f0da0(undefined1 param_1);
int FUN_004f1c20(undefined1 param_1);
int FUN_004f1f20(int param_1);

void FUN_004cbd90(int param_1)

{
  
  --(&DAT_0069eb4b)[param_1 * 0xe78];
  if ((&DAT_0069eb4b)[param_1 * 0xe78] == '\0') {
    if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\x01') {
      FUN_004de2e0(param_1,0,0xe,4,(&DAT_0069eb48)[param_1 * 0xe78],0xffffffff);
      if ((DAT_006adb1e != '\t') || (DAT_0069eb24 + 1 < (int)(uint)(&DAT_0069cf0c)[0])) {
        FUN_004c3c40(0x12,param_1,1,0xffffffff);
      }
      (&DAT_0069eb48)[param_1 * 0xe78] = 5;
    }
    else if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\0') {
      (&DAT_0069eb48)[param_1 * 0xe78] =
           (&DAT_0069df02)[(uint)(byte)(&DAT_0069eb35)[param_1 * 0xe78] * 0x20];
      (&DAT_0069eb4a)[param_1 * 0xe78] = FUN_004f1c20((&DAT_0069eb48)[param_1 * 0xe78]);
      (&DAT_0069eb4b)[param_1 * 0xe78] = (&DAT_0069eb4a)[param_1 * 0xe78];
    }
  }
  --(&DAT_0069eb3f)[param_1 * 0xe78];
  if ((&DAT_0069eb3f)[param_1 * 0xe78] == '\0') {
    if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\x01') {
      FUN_004de2e0(param_1,0,0xe,1,(&DAT_0069eb3c)[param_1 * 0xe78],0xffffffff);
      if ((DAT_006adb1e != '\t') || (DAT_0069eb24 + 1 < (int)(uint)(&DAT_0069cf0c)[0])) {
        FUN_004c3c40(0x16,param_1,1,0xffffffff);
      }
      (&DAT_0069eb3c)[param_1 * 0xe78] = 5;
    }
    else if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\0') {
      (&DAT_0069eb3c)[param_1 * 0xe78] =
           (char)((int)(uint)(byte)(&DAT_0069f2a3)[param_1 * 0xe78] >> 1);
      (&DAT_0069eb3e)[param_1 * 0xe78] = FUN_004f0da0((&DAT_0069eb3c)[param_1 * 0xe78]);
      (&DAT_0069eb3f)[param_1 * 0xe78] = (&DAT_0069eb3e)[param_1 * 0xe78];
    }
  }
  --(&DAT_0069f971)[param_1 * 0xe78];
  if ((&DAT_0069f971)[param_1 * 0xe78] == '\0') {
    if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\x01') {
      FUN_004de2e0(param_1,0,0xe,0,(&DAT_0069eb44)[param_1 * 0xe78],0xffffffff);
      if ((DAT_006adb1e != '\t') || (DAT_0069eb24 + 1 < (int)(uint)(&DAT_0069cf0c)[0])) {
        FUN_004c3c40(0x23,param_1,1,0xffffffff);
      }
      (&DAT_0069eb44)[param_1 * 0xe78] = 5;
    }
    else if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\0') {
      (&DAT_0069eb44)[param_1 * 0xe78] =
           (char)((int)(uint)(byte)(&DAT_0069f2a3)[param_1 * 0xe78] >> 1);
      (&DAT_0069f970)[param_1 * 0xe78] = FUN_004f1f20((&DAT_0069eb44)[param_1 * 0xe78]);
      (&DAT_0069f971)[param_1 * 0xe78] = (&DAT_0069f970)[param_1 * 0xe78];
    }
  }
  --(&DAT_0069eb52)[param_1 * 0xe78];
  if ((&DAT_0069eb52)[param_1 * 0xe78] == '\0') {
    if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\x01') {
      FUN_004de2e0(param_1,0,8,0,(&DAT_0069eb50)[param_1 * 0xe78],0xffffffff);
      if ((DAT_006adb1e != '\t') || (DAT_0069eb24 + 1 < (int)(uint)(&DAT_0069cf0c)[0])) {
        FUN_004c3c40(0x24,param_1,1,0xffffffff);
      }
      (&DAT_0069eb50)[param_1 * 0xe78] = 5;
    }
    else if ((&DAT_0069eb3b)[param_1 * 0xe78] == '\0') {
      (&DAT_0069eb50)[param_1 * 0xe78] =
           (char)((int)(uint)(byte)(&DAT_0069f2a3)[param_1 * 0xe78] >> 1);
      (&DAT_0069eb51)[param_1 * 0xe78] = 0x10;
      (&DAT_0069eb52)[param_1 * 0xe78] = (&DAT_0069eb51)[param_1 * 0xe78];
    }
  }
}
