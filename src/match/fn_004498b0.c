// MATCH: exact
// Oracle function at virtual address 0x004498b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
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

extern char DAT_0069c860;
extern int DAT_0069c998;
extern char DAT_006adb20;
extern int DAT_006be734;
extern int DAT_00713cf0;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
undefined * FUN_004087b0(int param_1);
int FUN_0043cf50(void);
int FUN_0043e580(void);
int FUN_004417d0(uint param_1,uint param_2);
int memcpy();
int strcpy();

void FUN_004498b0(void)

{
  int iVar1;
  
  iVar1 = DAT_006be734 + -0x5f >> 4;
  switch (DAT_00715090) {
  case 0:
    FUN_00406e20(4);
    FUN_0043cf50();
    break;
  default:
    if (iVar1 < 0xd) {
      DAT_0069c998 = FUN_004417d0(iVar1,DAT_00715090 + -1);
      if (DAT_0069c998 != 0) {
        DAT_0069c998--;
        memcpy(DAT_00713cf0,&DAT_006adb20 + DAT_0069c998 * 0xae,0xae);
        strcpy(&DAT_0069c860,(char *)FUN_004087b0(DAT_0069c998));
        FUN_00406e20(4);
        FUN_0043e580();
      }
    }
    break;
  }
}
