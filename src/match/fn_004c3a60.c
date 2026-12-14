// MATCH: exact
// Oracle function at virtual address 0x004c3a60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char DAT_0069ced4;
extern char DAT_0069cee7;
extern short DAT_0069cefa;
extern short DAT_0069cefc;
extern short DAT_0069cefe;
extern short DAT_0069cf00;
extern short DAT_0069cf02;
extern int DAT_0069cf08;
extern char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_006adb1e;
int FUN_004c3c40(undefined1 param_1,byte param_2,undefined1 param_3);

void FUN_004c3a60(void)

{
  struct {
    int mask;
    int loop;
  } f;

  f.mask = 0;
  f.mask = ((uint)(ushort)DAT_0069cefc + 0) ^ (uint)(ushort)DAT_0069cefe;
  DAT_0069cefc = DAT_0069cefe;
  for (f.loop = 0; f.loop < 0x13; f.loop = f.loop + 1) {
    if ((*(char *)((int)&DAT_0069ced4 + f.loop) + 0) != (&DAT_0069cee7)[f.loop]) {
      f.mask = f.mask | 1 << (f.loop + 9);
    }
    *(undefined *)((int)&DAT_0069ced4 + f.loop) = (&DAT_0069cee7)[f.loop];
  }
  if (DAT_0069cf00 != DAT_0069ced0) {
    f.mask = f.mask | 0x20000000;
    DAT_0069ced2 = DAT_0069ced0;
    DAT_0069ced0 = DAT_0069cf00;
  }
  if ((DAT_0069cefa + 0) != DAT_0069cf02) {
    f.mask = f.mask | 0x10000000;
    DAT_0069cefa = DAT_0069cf02;
  }
  DAT_0069cf08 = f.mask;
  if ((DAT_0069cf08 != 0) &&
      (((uint)(byte)DAT_006adb1e != 9) || ((int)(byte)DAT_0069cf0c > DAT_0069eb24 + 1))) {
    FUN_004c3c40(1,0,1,1,f.mask,0xffffffff);
  }
}
