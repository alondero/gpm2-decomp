// MATCH: exact
// Oracle function at virtual address 0x004bf8a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
undefined4 FUN_0042af30(uint param_1);
int FUN_004417d0(uint param_1,uint param_2);
int rand();

void FUN_004bf8a0(void)

{
  struct {
    int inner1;
    int inner2;
    int dead;
    int outer;
  } f;
  
  for (f.outer = 0; f.outer < 0x4e; f.outer = f.outer + 1) {
    if ((FUN_0042af30(f.outer) == 0) &&
        ((&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[f.outer * 0xae] * 0xe78] == 0) &&
        ((byte)(&DAT_006adb29)[f.outer * 0xae] <= 1)) {
      if ((uint)((rand() * 3) / 0x7fff) >= 0) {} goto scan;
      f.dead = 0x4e;
      goto scan_end;
  scan:
      for (f.inner1 = 0; f.inner1 < 0xd; f.inner1 = f.inner1 + 1) {
        for (f.inner2 = 0; f.inner2 < 3; f.inner2 = f.inner2 + 1) {
          if (FUN_004417d0(f.inner1,f.inner2) == 0) {
            (&DAT_006adb21)[f.outer * 0xae] = (undefined1)f.inner1;
            (&DAT_006adb22)[f.outer * 0xae] = (undefined1)f.inner2;
            (&DAT_006adb29)[f.outer * 0xae] = 0x10;
            (&DAT_006adb28)[f.outer * 0xae] = (&DAT_006adb29)[f.outer * 0xae];
            f.inner2 = 3;
            f.inner1 = 0xe;
          }
        }
      }
  scan_end:;
    }
  }
}
