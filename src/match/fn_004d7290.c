// MATCH: exact
// Oracle function at virtual address 0x004d7290. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern short DAT_006dc7e0;
extern char DAT_00705cf0;
extern char DAT_0071a840;
extern char DAT_0071a844;
extern char s_handfont_edy_0071a830[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004d7390(void);
int FUN_004d75a0(void);
int FUN_004d77a0(void);

void FUN_004d7290(void)

{
  int local_8;
  
  local_8 = 1;
  FUN_00403340(s_handfont_edy_0071a830,&DAT_00705cf0,0xe000);
  FUN_004d77a0();
  FUN_0044e0e0(FUN_004d7390,FUN_004d75a0,FUN_0040bd00);
  FUN_0044e240(0,&DAT_0071a840,0x23a,0x167,0,0x402e,0,7,0);
  FUN_0044e240(0,&DAT_0071a844,0x23a,0x199,0,0x400d,0,1,0);
  for (; local_8 < 0xf; local_8 = local_8 + 1) {
    FUN_0044e800(0,0x48,local_8 * 0x10 + 0x50,0x181,0x10);
  }
  if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) == 0) {
    FUN_00450010(1);
  }
  FUN_004508b0();
  FUN_0044ead0(0);
}
