// MATCH: exact
// Oracle function at virtual address 0x004f36f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_005b0220;
extern unsigned char DAT_006dd500;
extern int DAT_00715090;
extern unsigned char DAT_0071b2f8;
extern unsigned char DAT_0071b2fc;
extern unsigned char DAT_0071b300;
int FUN_00406830(int param_1,int param_2);
int FUN_00406e20(int param_1);
int FUN_004f3660(undefined4 param_1);
int FUN_004f38d0(void);
int FUN_004f3d40(void);
int FUN_004f4190(void);
int FUN_004f4600(void);
int atoi();
int sprintf();

void FUN_004f36f0(void)

{
  int iVar1;
  
  switch(DAT_00715090) {
  case 0:
    FUN_00406e20(0);
    break;
  case 1:
    switch(DAT_005b0220) {
    case 1:
      FUN_004f38d0();
      break;
    case 2:
      FUN_004f3d40();
      break;
    case 3:
      FUN_004f4190();
      break;
    case 4:
      FUN_004f4600();
      break;
    }
    break;
  case 2:
    iVar1 = atoi(&DAT_006dd500 + 0xc8);
    if (iVar1 < 100) {
      sprintf(&DAT_006dd500 + 0xc8,&DAT_0071b2f8,iVar1 + 1);
      FUN_00406830(4,0);
      FUN_004f3660(1);
    }
    break;
  case 3:
    iVar1 = atoi(&DAT_006dd500 + 0xc8);
    if (1 < iVar1) {
      sprintf(&DAT_006dd500 + 0xc8,&DAT_0071b2fc,iVar1 + -1);
      FUN_00406830(4,0);
      FUN_004f3660(1);
    }
    break;
  case 4:
    iVar1 = atoi(&DAT_006dd500 + 0xc8);
    iVar1 = (iVar1 < 100 ? iVar1 : 100) > 1 ? (iVar1 < 100 ? iVar1 : 100) : 1;
    sprintf(&DAT_006dd500 + 0xc8,&DAT_0071b300,iVar1);
    FUN_00406830(4,0);
    FUN_004f3660(1);
    break;
  }
}
