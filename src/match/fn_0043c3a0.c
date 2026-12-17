// MATCH: exact
// Oracle function at virtual address 0x0043c3a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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

extern unsigned char DAT_005c80e0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069eb45;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069eccc;
extern unsigned char DAT_0069ed20;
extern unsigned char DAT_0069ed3e;
extern unsigned char DAT_0069edb6;
extern unsigned char DAT_0069edd4;
extern unsigned char DAT_0069edf2;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_0069f504;
extern unsigned char DAT_0069f508;
extern unsigned char DAT_0069f50c;
extern unsigned char DAT_0069f510;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_0069f9ad;
extern unsigned char DAT_006a16a3;
extern unsigned char DAT_006a338d;
extern unsigned char DAT_006a338e;
extern unsigned char DAT_006a338f;
extern unsigned char DAT_006a3390;
extern unsigned char DAT_006a3393;
extern unsigned char DAT_006a5efb;
extern unsigned char DAT_006a7be5;
extern unsigned char DAT_006a7be6;
extern unsigned char DAT_006a7be7;
extern unsigned char DAT_006a7be8;
extern unsigned char DAT_006a7beb;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006b2e40;
extern unsigned char DAT_00716256;
extern unsigned char DAT_007180f0;
extern unsigned int _DAT_0069f4ec;
int FUN_0040d760(void);
int FUN_00430f10(void);
int FUN_0043cad0(void);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_00444910(void);
int FUN_00447820(void);
int FUN_00447990(void);
int FUN_00447bd0(void);
int FUN_00447d40(void);
int FUN_004724d0(void);
int FUN_004f1b80(void);
int rand();


void FUN_0043c3a0(void)

{
  struct frame {
    int countdown;
    int row;
    int result;
    int values [11];
  } f;

  f.row = 0;
  f.values[0] = 10;
  f.values[1] = 10;
  f.values[2] = 7;
  f.values[3] = 7;
  f.values[4] = 4;
  f.values[5] = 4;
  f.values[6] = 2;
  f.values[7] = 2;
  f.values[8] = 1;
  f.values[9] = 1;
  if ((&DAT_0069f2a4)[f.row * 0xe78] == '\x01') {
    DAT_0069eb3b = 0;
    DAT_006a16a3 = 1;
  }
  else if ((&DAT_0069f2a4)[f.row * 0xe78] == '\x03') {
    DAT_0069eb3b = 0;
    DAT_006a5efb = 1;
    f.result = FUN_004417d0(8,0);
    if (f.result != 0) {
      f.result = f.result + -1;
      for (f.values[10] = 0; f.values[10] < 5; f.values[10] = f.values[10] + 1) {
        (&DAT_006adb2b)[f.values[10] + f.result * 0xae] = 4;
      }
    }
    f.result = FUN_004417d0(8,1);
    if (f.result != 0) {
      f.result = f.result + -1;
      for (f.values[10] = 0; f.values[10] < 5; f.values[10] = f.values[10] + 1) {
        (&DAT_006adb2b)[f.values[10] + f.result * 0xae] = 4;
      }
    }
  }
  else if ((&DAT_0069f2a4)[f.row * 0xe78] == '\x04') {
    DAT_0069eb3b = 0;
    DAT_006a3393 = 1;
    DAT_006a338d = 0;
    DAT_006a3390 = DAT_0069f9ad;
    DAT_006a338e = 0x10;
    DAT_006a338f = 3;
  }
  else if ((&DAT_0069f2a4)[f.row * 0xe78] == '\x05') {
    DAT_0069eb3b = 0;
    DAT_006a7beb = 1;
    DAT_006a7be5 = 0;
    DAT_006a7be8 = DAT_006a7be5;
    DAT_006a7be6 = 0x10;
    DAT_006a7be7 = 3;
  }
  FUN_00444910();
  FUN_00430f10();
  if ((&DAT_0069f2a4)[f.row * 0xe78] != '\0') {
    (&DAT_0069f98a)[f.row * 0xe78] = DAT_00716256;
  }
  for (; f.row < 0xd; f.row = f.row + 1) {
    *(undefined2 *)(&DAT_005c80e0 + f.row * 2) = 0;
    if ((&DAT_0069f98a)[f.row * 0xe78] == '\0') {
      *(undefined4 *)(&DAT_0069f4ec + f.row * 0xe78) = 20000000;
    }
    else {
      *(int *)(&DAT_0069f4ec + f.row * 0xe78) =
           f.values[(byte)(&DAT_0069f2a3)[f.row * 0xe78]] * 1000000;
      *(uint *)(&DAT_0069f4ec + f.row * 0xe78) =
           (100 - (uint)(byte)(&DAT_0069f98a)[f.row * 0xe78] * 10) *
           *(int *)(&DAT_0069f4ec + f.row * 0xe78);
      *(uint *)(&DAT_0069f4ec + f.row * 0xe78) =
           *(uint *)(&DAT_0069f4ec + f.row * 0xe78) / 100;
    }
    *(uint *)(&DAT_0069f50c + f.row * 0xe78) = *(uint *)(&DAT_0069f4ec + f.row * 0xe78) >> 2;
    *(undefined4 *)(&DAT_0069f504 + f.row * 0xe78) =
         *(undefined4 *)(&DAT_0069f4ec + f.row * 0xe78);
    *(undefined4 *)(&DAT_0069f508 + f.row * 0xe78) =
         *(undefined4 *)(&DAT_0069f4ec + f.row * 0xe78);
    (&DAT_0069f510)[f.row * 0xe78] = 10;
    if ((&DAT_0069eb3b)[f.row * 0xe78] == '\x01') {
      (&DAT_0069eb50)[f.row * 0xe78] = 5;
      (&DAT_0069eb45)[f.row * 0xe78] = 10;
      (&DAT_0069eb44)[f.row * 0xe78] = 4;
    }
  }
  if (DAT_0069f2a4 == '\x01') {
    _DAT_0069f4ec = 20000000;
  }
  else if (DAT_0069f2a4 == '\x05') {
    _DAT_0069f4ec = 50000000;
  }
  else if (DAT_0069f2a4 == '\x02') {
    for (f.row = 0; f.row < 9; f.row = f.row + 1) {
      (&DAT_0069f050)[f.row] = 10;
    }
  }
  if (DAT_0069f2a4 == '\x01') {
    f.countdown = -1;
    do {
      f.countdown = f.countdown + 1;
    } while (*(short *)(&DAT_006b2e40 + f.countdown * 0x1a) != 0);
    *(undefined2 *)(&DAT_0069eccc + f.countdown * 2) = 31000;
    for (f.row = 0; f.row < 0x1e; f.row = f.row + 1) {
      if (*(int *)(&DAT_007180f0 + f.row * 4) == 0) {
        (&DAT_0069ed20)[f.row] = (undefined1)f.countdown;
        *(undefined4 *)(&DAT_0069ed3e + f.row * 4) = 1000000;
        (&DAT_0069edb6)[f.row] = 0x11;
        (&DAT_0069edd4)[f.row] = 0x11;
        (&DAT_0069edf2)[f.row] = 0;
      }
    }
  }
  FUN_0040d760();
  FUN_004f1b80();
  FUN_0043cad0();
  FUN_00447820();
  FUN_00447990();
  FUN_00447bd0();
  FUN_00447d40();
  FUN_004724d0();
  f.countdown = (rand() * 3) / 0x7fff;
  for (f.row = 0; f.row < 0x1a; f.row++) {
    if ((*(short *)(&DAT_006b2e40 + f.row * 0x1a) == 4) && (f.countdown-- == 0)) {
      for (f.countdown = 0; f.countdown < 0xe; f.countdown++) {
        if ((&DAT_0069eb3b)[f.countdown * 0xe78] == '') {
          *(undefined2 *)(&DAT_0069eccc + f.row * 2 + f.countdown * 0xe78) = 1;
        }
      }
      return;
    }
  }
}
