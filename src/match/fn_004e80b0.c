// MATCH: exact
// Oracle function at virtual address 0x004e80b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005b0c90;
extern unsigned int DAT_005b42f4;
extern unsigned char DAT_005bb142;
extern unsigned int DAT_005bb144;
extern unsigned int DAT_005bb148;
extern unsigned int DAT_006dc704;
extern unsigned char DAT_0071afe4;
extern unsigned short _DAT_005b42f0;
extern char s_general_edy_0071afd8[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_004e5b00(undefined4 param_1,undefined4 param_2,int param_3,uint param_4);
int FUN_004e8160(void);
int FUN_004e81d0(void);


void FUN_004e80b0(undefined1 param_1,undefined4 param_2,undefined4 param_3)

{
  DAT_005b42f4 = param_3;
  DAT_005bb142 = param_1;
  DAT_005bb148 = param_2;
  _DAT_005b42f0 = 0;
  FUN_004e5b00(&DAT_005b0c90,param_1,0,0);
  DAT_005bb144 = &DAT_005b0c90;
  FUN_00403340(s_general_edy_0071afd8,DAT_006dc704,0x14a0);
  FUN_0044e0e0(FUN_004e8160,FUN_004e81d0,FUN_00407550);
  FUN_0044e240(1,&DAT_0071afe4,0x23a,0x199,0,0x400d,0,1,0);
  FUN_0044ead0(0);
}
