// MATCH: exact
// Oracle function at virtual address 0x004e7900. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_005bb144;
extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern char DAT_0071af8c;
extern char DAT_0071af90;
extern char DAT_0071af94;
extern char s_general_edy_0071af80[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_00450010(int param_1);
int FUN_004508d0(void);
int FUN_004b3bb0(void);
int FUN_004e7a80(void);
int FUN_004e7af0(void);
int FUN_004e7d60(void);

void FUN_004e7900(int param_1,int param_2)

{
  DAT_005bb144 = param_2;
  if (DAT_00645d02 != 10) {
    FUN_004b3bb0();
  }
  DAT_0069c994 = param_1;
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_general_edy_0071af80,DAT_006dc704,0x3de0);
  FUN_0044e0e0(FUN_004e7af0,FUN_004e7d60,FUN_004e7a80);
  FUN_0044e240(1,&DAT_0071af8c,0x23a,0x199,0,0x400d,0,1,0);
  if (1 < *(short *)(DAT_005bb144 + 0x3660)) {
    FUN_0044e240(2,&DAT_0071af90,500,0x199,0,0x4027,0,5,0);
    FUN_0044e240(3,&DAT_0071af94,0x1ae,0x199,0,0x4025,0,3,0);
    FUN_0044e800(4,0x82,0x28,10,10);
    if (param_1 == 0) {
      FUN_0044fe20(3,0);
    }
    else if (*(short *)(DAT_005bb144 + 0x3660) + -1 <= param_1) {
      FUN_0044fe20(2,0);
    }
  }
  FUN_0044e800(5,10,0x1b8,10,10);
  if (DAT_00645d02 != 10) {
    FUN_004508d0();
  }
  FUN_00450010(0);
  FUN_0044ead0(0);
}
