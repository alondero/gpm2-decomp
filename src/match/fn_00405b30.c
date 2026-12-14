// MATCH: exact
// Oracle function at virtual address 0x00405b30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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

extern unsigned int DAT_006be6f0;
extern unsigned int DAT_006be6f4;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8eec;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_006e9330;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_006f7374;
extern unsigned char DAT_00713d00;
extern unsigned int DAT_00715088;
extern unsigned int DAT_0071508c;
extern unsigned int DAT_00715090;
extern unsigned int DAT_00715094;
extern unsigned char DAT_007153fc;
extern unsigned int DAT_0071b33c;
extern unsigned int _DAT_006e8b00;
int FUN_00407980(void);
int FUN_00408280(undefined4 param_1);
int FUN_00411bf0(byte *param_1);
int FUN_00451550(void);
int FUN_004f50e0(int param_1);
int strcpy();


void FUN_00405b30(char *param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,undefined4 param_6)

{
  if (DAT_0071b33c != 0) {
    FUN_004f50e0(0);
  }
  FUN_00451550();
  _DAT_006e8b00 = (uint)(byte)DAT_007153fc;
  DAT_00715088 = 0;
  DAT_0071508c = 0;
  DAT_00715094 = 0;
  DAT_00715090 = 9999;
  DAT_006be6f0 = param_5;
  DAT_006be6f4 = param_6;
  strcpy(&DAT_00713d00,param_1);
  FUN_00411bf0(&DAT_00713d00);
  DAT_006f734c = param_2 & 0xffe0;
  DAT_006e9330 = param_3 & 0xffe0;
  if ((param_4 & 2) != 0) {
    DAT_006e8eec = 0x28;
  }
  else {
    if ((param_4 & 4) != 0) {
      DAT_006e8eec = 600 - DAT_006f734c;
    }
    else {
      DAT_006e8eec = 0x280 - DAT_006f734c >> 1;
    }
  }
  DAT_006be744 = 0x32;
  if ((param_4 & 1) != 0) {
    DAT_006e8eec = 0x10;
    DAT_006be744 = 0x20;
    DAT_006f734c = 0x260;
    DAT_006e9330 = 0x1a0;
  }
  DAT_006f7374 = DAT_006dc704;
  FUN_00407980();
  DAT_006e8ef0 = 10;
  if ((param_4 & 8) != 0) {
    DAT_0071508c = DAT_0071508c | 8;
  }
  else {
    FUN_00408280(1);
  }
}
