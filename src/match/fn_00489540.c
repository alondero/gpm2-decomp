// MATCH: exact
// Oracle function at virtual address 0x00489540. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a1;
extern char DAT_006adb8b;
extern unsigned char DAT_006b47fa;
extern unsigned char DAT_006b4808;

undefined4 FUN_00489540(int param_1)

{
  if (!(((((((&DAT_0069f2a1)[*(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0xe78] == '\0') &&
        ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0xe78] != '\x02')) &&
       (*(short *)(param_1 * 0x606 - -0x22 + DAT_00638ba8) != -1)) &&
      ((((*(byte *)(param_1 * 0x606 - -0x26 + DAT_00638ba8) != '\x02' ||
         (*(byte *)((param_1 + -2) * 0x606 - -0x514 + DAT_00638ba8) >= 8)) ||
        (*(byte *)((param_1 + -1) * 0x606 - -0x514 + DAT_00638ba8) >= 8)) &&
       (((&DAT_006adb8b)[*(short *)(param_1 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] == '\0' &&
        (*(short *)(&DAT_006b47fa +
                   *(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0x1b0 +
                   (uint)*(byte *)(param_1 * 0x606 - -0x26 + DAT_00638ba8) * 0x90) != -1)))))) &&
     ((&DAT_006b4808)
      [*(short *)(param_1 * 0x606 - -0x24 + DAT_00638ba8) * 0x1b0 +
       (uint)*(byte *)(param_1 * 0x606 - -0x26 + DAT_00638ba8) * 0x90] != '\0')))) {
    return 0;
  } else {
    return 1;
  }
}
