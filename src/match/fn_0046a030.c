// MATCH: exact
// Oracle function at virtual address 0x0046a030. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

#pragma pack(push, 1)
typedef struct { unsigned char b[144]; } _copy_144;
#pragma pack(pop)
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b4780;
extern short DAT_006dc7e0;
extern char DAT_00715080;
extern int DAT_00715090;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_0044ea90(int a1);
int FUN_00469f20(void);

void FUN_0046a030(void)

{
  undefined4 local_94 [36];
  
  switch (DAT_00715090) {
  case 0:
    if (DAT_0069c99c == DAT_0069c998) {
      FUN_00406e20(0);
    }
    else {
      FUN_00406e20(4);
      *(_copy_144 *)(local_94) = *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + DAT_0069c998 * 0x90 + DAT_006dc7e0 * 0x1b0));
      *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + DAT_0069c998 * 0x90 + DAT_006dc7e0 * 0x1b0)) = *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + DAT_0069c99c * 0x90 + DAT_006dc7e0 * 0x1b0));
      *(_copy_144 *)((undefined4 *)(&DAT_006b4780 + DAT_0069c99c * 0x90 + DAT_006dc7e0 * 0x1b0)) = *(_copy_144 *)(local_94);
      DAT_00715080 = 0xff;
      FUN_0044ea90(0);
    }
    break;
  default:
    DAT_0069c998 = DAT_00715090 + -1;
    FUN_00469f20();
    FUN_00407470();
    break;
  }
}
