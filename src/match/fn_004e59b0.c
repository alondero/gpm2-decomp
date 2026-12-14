// MATCH: exact
// Oracle function at virtual address 0x004e59b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005b4300;
extern unsigned short DAT_005b7960;
extern unsigned char DAT_005b7ae0;
extern unsigned char DAT_0071ac6c;
extern unsigned char DAT_0071ac70;
extern unsigned char DAT_0071ac74;
extern unsigned short _DAT_005b42f0;
extern unsigned short _DAT_005bb140;
extern unsigned short _DAT_005be7b0;
int FUN_004e5b00(undefined4 param_1,undefined4 param_2,int param_3,uint param_4);
undefined4 FUN_004e7850(int param_1,byte param_2);


void FUN_004e59b0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  switch(param_1) {
  case 0:
    DAT_005b7960 = 0;
    _DAT_005bb140 = 0;
    _DAT_005be7b0 = 0;
    _DAT_005b42f0 = 0;
    DAT_0071ac6c = 0;
    DAT_0071ac74 = 0;
    DAT_0071ac70 = 0;
    break;
  case 0x22:
    FUN_004e5b00(&DAT_005b7ae0,param_1,param_2,param_3);
    break;
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
    FUN_004e5b00(&DAT_005b4300,param_1,param_2,param_3);
    break;
  default:
    if (FUN_004e7850(&DAT_005b4300,param_1) != 0) {
      FUN_004e5b00(&DAT_005b4300,param_1,param_2,param_3);
    }
    break;
  }
}
