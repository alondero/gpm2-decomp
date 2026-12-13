// MATCH: exact
// Oracle function at virtual address 0x004ef440. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern int DAT_0069c994;
extern unsigned short DAT_006b4754;
extern char DAT_006be750;
extern short DAT_006dc7e0;
extern char DAT_0071b298;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004e06a0(int param_1);
int FUN_004ef570(void);
int FUN_004efa60(void);

void FUN_004ef440(void)

{
  int local_8;
  
  DAT_0069c994 = (int)DAT_006dc7e0;
  if (DAT_00645d02 == 10) {
    FUN_0044e0e0(FUN_004ef570,FUN_004efa60,FUN_00407550);
  }
  else {
    FUN_0044e0e0(FUN_004ef570,FUN_004efa60,FUN_0040bd00);
  }
  FUN_0044e240(0,&DAT_0071b298,0x23a,0x199,0,0x400d,0,1,0);
  for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
    FUN_0044e240(local_8,&DAT_006be750 + local_8 * 0x24,0x1c,local_8 * 0x26 + 0x58,5,0,0,0,0);
  }
  if (DAT_00645d02 == 10) {
    FUN_00450010(0);
  }
  else {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
  if ((DAT_006b4754 & 8) != 0) {
    FUN_004e06a0(0x1a);
  }
}
