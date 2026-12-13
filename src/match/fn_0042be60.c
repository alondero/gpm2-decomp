// MATCH: exact
// Oracle function at virtual address 0x0042be60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006adb40;
int rand();

void FUN_0042be60(void)

{
  struct {
    int local_10;
    int uVar1;
    int local_8;
  } s;
  
  for (s.local_10 = 0; s.local_10 < 0x1e; s.local_10 = s.local_10 + 1) {
    if (*(ushort *)(&DAT_006adb40 + (s.local_10 + 0x30) * 0xae) == 0) {
      s.uVar1 = (int)(char)(&DAT_006adb34)[(s.local_10 + 0x30) * 0xae];
      for (s.local_8 = 0; s.local_8 < 0xc; s.local_8 = s.local_8 + 1) {
        (&DAT_006adb2b)[s.local_8 + (s.local_10 + 0x30) * 0xae] = (char)((rand() << 2) / 0x7fff);
      }
      (&DAT_006adb34)[(s.local_10 + 0x30) * 0xae] = s.uVar1;
    }
  }
}
