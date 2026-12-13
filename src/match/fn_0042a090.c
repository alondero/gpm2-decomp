// MATCH: exact
// Oracle function at virtual address 0x0042a090. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_006b742c;
extern char DAT_006e9328;
extern int DAT_00715ca4;
int FUN_0040b0a0(void);
int FUN_0040bd30(char param_1);
int FUN_00424d80(int param_1,undefined4 param_2,undefined4 param_3);
int FUN_00425900(int param_1);
int FUN_00426fe0(int param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0042a090(void)

{
  switch(DAT_00715ca4) {
  case 0:
    FUN_00425900(0x48);
    break;
  case 1:
    FUN_00425900(0x4a);
    break;
  case 2:
    FUN_00425900(0x49);
    break;
  case 3:
    FUN_00425900(0x47);
    break;
  default:
    if (DAT_00715ca4 < 0x11) {
      DAT_0069c994 = 4;
      FUN_0040bd30(8);
      DAT_006b742c = 0x100;
      FUN_00426fe0(DAT_00715ca4 + -4,10000,1,500,5000);
      FUN_0044d6a0(0,0,0x280,0x1cc);
    }
    else if (DAT_00715ca4 < 0x88) {
      DAT_0069c994 = 2;
      DAT_006e9328 = 6;
      FUN_0040bd30(7);
      DAT_006b742c = 0x100;
      FUN_00424d80((int)(DAT_00715ca4 - 0x11) / 4,10000,1,
                   500,5000);
      FUN_0044d6a0(0,0,0x280,0x1cc);
    }
    else {
      FUN_0040b0a0();
    }
    break;
  }
}
