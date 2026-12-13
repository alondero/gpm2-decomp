// MATCH: exact
// Oracle function at virtual address 0x00430cf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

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

extern unsigned char DAT_0069eb6d;
extern unsigned char DAT_0069ebcc;
extern unsigned char DAT_0069ebdf;
extern unsigned char DAT_0069ebf2;
extern unsigned char DAT_0069ed1e;
extern unsigned char DAT_0069f2b2;
extern unsigned char DAT_0069f2b3;
extern unsigned char DAT_0069f2b4;
extern unsigned char DAT_0069f624;
extern unsigned char DAT_0069f626;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_00715f80;
int FUN_00430f10(void);
int FUN_00474f00(uint param_1);
byte * FUN_004c9950(int param_1,int param_2);
int memset();

void FUN_00430cf0(void)

{
  int local_c;
  int local_8;
  
  for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
    *(undefined2 *)(&DAT_0069f626 + local_8 * 0xe78) = 0;
    *(undefined2 *)(&DAT_0069f624 + local_8 * 0xe78) = 0;
    (&DAT_0069ed1e)[local_8 * 0xe78] = 0;
    for (local_c = 0; local_c < 0x13; local_c = local_c + 1) {
      (&DAT_0069ebcc)[local_8 * 0xe78 + local_c] = 0;
      (&DAT_0069ebf2)[local_8 * 0xe78 + local_c] = 0;
      if ((&DAT_0069eb6d)[local_8 * 0xe78 + local_c + 0] == (&DAT_0069ebdf)[local_8 * 0xe78 + local_c]) {
        if ((&DAT_00715f80)[local_c] - 1 == FUN_004c9950(local_8,local_c)) {
        }
        else {
          (&DAT_0069eb6d)[local_8 * 0xe78 + local_c] = 0;
        }
      }
    }
    FUN_00474f00(local_8);
    (&DAT_0069f2b2)[local_8 * 0xe78] = 0;
    (&DAT_0069f2b3)[local_8 * 0xe78] = 0;
    (&DAT_0069f2b4)[local_8 * 0xe78] = 0;
  }
  FUN_00430f10();
  for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
    memset(&DAT_006adb20 + local_8 * 0xae + 0x3c,-1,0x11);
  }
}
