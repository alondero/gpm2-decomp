// MATCH: exact
// Oracle function at virtual address 0x004e9dd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern char DAT_006adb22;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;
extern int DAT_006b7430;

int FUN_004e9dd0(void)

{
  int local_10;
  int local_c;
  int local_8;
  
  for (local_c = 0, local_10 = 0; (int)local_c < 0x1a; local_c = local_c + 1) {
    for (local_8 = 0; (int)local_8 < 0x4e; local_8 = local_8 + 1) {
      if (((byte)(&DAT_006adb58)[local_8 * 0xae] == local_c) &&
         (((((byte)(&DAT_006adb22)[local_8 * 0xae] < 2 &&
            ((&DAT_006adb21)[local_8 * 0xae] != '\x0e')) &&
           ((&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[local_8 * 0xae] * 0xe78] != '\x02')) ||
          (*(unsigned short *)(&DAT_006adb5a + local_8 * 0xae) > 0)))) {
        (&DAT_006b7430)[local_10] = (uint)(unsigned short)local_c << 0x10 | local_8 & 0xffff;
        local_10 = local_10 + 1;
      }
    }
  }
  return local_10;
}
