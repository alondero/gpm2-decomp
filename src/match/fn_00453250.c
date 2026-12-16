// MATCH: exact
// Oracle function at virtual address 0x00453250. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0068040c;
extern int DAT_0069c99c;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
undefined4 FUN_004523e0(int param_1,uint param_2);
int FUN_00452f10(uint param_1,int param_2);
int FUN_00453320(void);
int FUN_004534a0(void);

void FUN_00453250(void)

{
  int iVar1;
  
  switch (DAT_00715090) {
  case 1:
    FUN_00406e20(4);
    DAT_0069c99c = FUN_004523e0((int)DAT_006dc7e0,DAT_006e8b04);
    if (DAT_0069c99c < 0) {
      FUN_004534a0();
    }
    else {
      FUN_00453320();
    }
    break;
  case 0:
    FUN_00406e20(0);
    DAT_006e8b04 = DAT_0068040c;
    break;
  default:
    iVar1 = DAT_006e8b04;
    DAT_006e8b04 = DAT_00715090 + -2;
    FUN_00452f10(iVar1,1);
    FUN_00452f10(DAT_006e8b04,1);
    break;
  }
}
