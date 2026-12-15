// MATCH: exact
// Oracle function at virtual address 0x004c2ff0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

typedef struct {
  short first;
  unsigned short second;
  unsigned short third;
  unsigned short fourth;
} F432_ROW;

extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f3c8;
extern unsigned char DAT_0069f3ca;
extern unsigned char DAT_0069f3cc;
extern unsigned char DAT_0069f3ce;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61c;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb57;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;
undefined4 FUN_00411200(int param_1,int param_2,undefined4 param_3);
int FUN_004417d0(uint param_1,uint param_2);

void FUN_004c2ff0(int param_1)

{
  struct {
    int counter;
    int result;
  } frame;
  
  frame.counter = 0;
  FUN_00411200(param_1,DAT_006adb1e,*(undefined2 *)(&DAT_0069f61c + param_1 * 0xe78));
  *(ushort *)(&DAT_0069f3e2 + (uint)DAT_006adb1e * 0x1c + param_1 * 0xe78) =
       (ushort)(byte)(&DAT_0069f2a6)[param_1 * 0xe78];
  for (; frame.counter < 3; frame.counter = frame.counter + 1) {
    frame.result = FUN_004417d0(param_1,frame.counter) - 1;
    if (frame.result == -1) {
      ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (uint)DAT_006adb1e * 0x1c))[frame.counter].first = 0xff;
    }
    else {
      ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (uint)DAT_006adb1e * 0x1c))[frame.counter].first =
           (short)(char)(&DAT_006adb20)[frame.result * 0xae];
      ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (uint)DAT_006adb1e * 0x1c))[frame.counter].second =
           (ushort)(byte)(&DAT_006adb58)[frame.result * 0xae];
      ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (uint)DAT_006adb1e * 0x1c))[frame.counter].third =
           *(undefined2 *)(&DAT_006adb5a + frame.result * 0xae);
      ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (uint)DAT_006adb1e * 0x1c))[frame.counter].fourth =
           (ushort)(byte)(&DAT_006adb57)[frame.result * 0xae];
    }
  }
}
