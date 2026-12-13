// MATCH: exact
// Oracle function at virtual address 0x004d7f60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005c80e0;
extern unsigned int DAT_0069c998;
extern int DAT_0069c99c;
extern short DAT_006dc7e0;
extern int DAT_0071760c;
extern char DAT_0071a878;
extern char DAT_0071a87c;
extern char DAT_0071a880;
extern char DAT_0071a884;
extern char DAT_0071a888;
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_00450010(int param_1);
int FUN_004c3df0(void);
int FUN_004d7af0(void);
int FUN_004d8130(int param_1,int param_2,undefined4 param_3);
int FUN_004d81c0(void);

void FUN_004d7f60(void)

{
  if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) >= 1) {
    DAT_0069c998 = (int)*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) | DAT_0069c99c << 8;
    FUN_0044e0e0(FUN_004d7af0,FUN_004d81c0,FUN_00407550);
    FUN_0044e240(1,&DAT_0071a878,500,0x199,0,0x4027,0,5,0);
    FUN_0044e240(2,&DAT_0071a87c,0x1ae,0x199,0,0x4025,0,3,0);
    if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) < 2) {
      FUN_00450010(DAT_0071760c + -1);
      FUN_00450010(DAT_0071760c + -2);
    }
    else {
      if (DAT_0069c99c <= 0) {
        FUN_0044fe20(2,0);
      }
      if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) + -1 <= DAT_0069c99c) {
        FUN_0044fe20(1,0);
      }
    }
    FUN_0044e240(3,&DAT_0071a880,0x23a,0x135,0,0x20,0,0xf,0);
    FUN_004d8130((int)DAT_006dc7e0,DAT_0069c99c,DAT_0071760c + -1);
    FUN_0044e240(1,&DAT_0071a884,0x23a,0x167,0,0x402e,0,7,0);
    FUN_0044e240(2,&DAT_0071a888,0x23a,0x199,0,0x400d,0,1,0);
    FUN_0044ead0(0);
  }
  else {
    FUN_004c3df0();
  }
}
