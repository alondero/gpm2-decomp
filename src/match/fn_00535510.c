// MATCH: exact
// Oracle function at virtual address 0x00535510. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef void *HDDEDATA;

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

extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054bb60[];
extern int DAT_0054cf90[];
extern unsigned char DAT_00661100;
extern unsigned char DAT_0066dc37;
extern int DAT_0054cb58;
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_00535760(int param_1,int param_2,int param_3,int param_4);
void FUN_00535a00(void);
int FUN_00535b30(int param_1);


void FUN_00535510(int param_1,char *param_2,int param_3)

{
  char *local_4;
  
  local_4 = param_2 + 1;
  switch(*(int *)(local_4 + 2)) {
  case 0x3b:
  case 0x43:
  case 0x4c:
  case 0x52:
  case 0x8a:
  case 0xfe:
    if (FUN_00535760(param_1,*(int *)(local_4 + 2),(int)param_2,param_3) != 0) {
      return;
    }
    _asm jmp LAB_00535666
  }
LAB_00535666:
  DAT_0054cf90[DAT_0054cb58] = param_3;
  DAT_0054bb60[DAT_0054cb58] = (int)param_2;
  DAT_0054a8a0[DAT_0054cb58] = param_1;
  DAT_005498f0[DAT_0054cb58] = *(int *)(local_4 + 2);
  DAT_00548900[DAT_0054cb58] = FUN_00535b30(DAT_0054cb58);
  if (DAT_00548900[DAT_0054cb58] != 0) {
    DAT_0054cb58 = DAT_0054cb58 + 1;
    if (DAT_0054cb58 >= 1000) {
      DAT_0054cb58 = DAT_0054cb58 - 1;
    }
    if (0x19 < DAT_0054cb58) {
      FUN_00535a00();
      if (DAT_0066dc37 != '\0') {
        DAT_00661100 = 8;
        FUN_00482840(0x20,1);
      }
    }
  }
  else {
    FUN_00535a00();
    if (DAT_0066dc37 != '\0') {
      DAT_00661100 = 8;
      FUN_00482840(0x20,1);
    }
  }
}
