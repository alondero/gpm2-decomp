// MATCH: exact
// Oracle function at virtual address 0x004a41b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
typedef struct { undefined4 values[37]; } fixture_record_004a41b0;
extern fixture_record_004a41b0 DAT_006ac440;
extern char DAT_006adb8a;
extern char DAT_006adb8b;
extern char DAT_006b65f0;
extern int DAT_00715078;
int FUN_0040bd00(void);
int FUN_0044ead0(undefined4 param_1);

void FUN_004a41b0(void)

{
  if (DAT_00715078 == 0x61) {
    ++(&DAT_0069cf0e)[(int)(short)DAT_0069eb24];
    if ((int)(short)(&DAT_0069cf0e)[(int)(short)DAT_0069eb24] == 0x14) {
      (&DAT_0069cf0e)[(int)(short)DAT_0069eb24] = 0;
    }
    DAT_006ac440 = *(fixture_record_004a41b0 *)(&DAT_006b65f0 +
                    (int)(short)(&DAT_0069cf0e)[DAT_0069c998] * 0x94);
    FUN_0044ead0(0);
  }
  else if (DAT_00715078 == 0x6a) {
    DAT_006adb8b = 3;
    DAT_006adb8a = 3;
  }
  else {
    FUN_0040bd00();
  }
}
