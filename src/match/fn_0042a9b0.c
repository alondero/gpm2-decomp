// MATCH: exact
// Oracle function at virtual address 0x0042a9b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_006b7428;
extern unsigned int DAT_006b7580;
extern unsigned char DAT_006e574c;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_00715090;
int FUN_00406e20(byte param_1);
int FUN_00415ee0(void);
int FUN_00416e90(void);
int FUN_0042a4c0(int param_1,int param_2);
int FUN_0042a680(int param_1);

void FUN_0042a9b0(void)

{
  int iVar1;
  
  switch (DAT_00715090) {
  case 0:
    FUN_00406e20(4);
    FUN_00415ee0();
    break;
  case 1:
    FUN_00406e20(4);
    DAT_0069c994 = 0x4e;
    DAT_006e8b04 = 0xe;
    DAT_006b7428 = *(undefined4 *)(&DAT_006e574c + DAT_006b7580 * 0x40);
    DAT_0069c994 = DAT_006b7428;
    FUN_00416e90();
    break;
  default:
    iVar1 = DAT_006b7580;
    DAT_006b7580 = DAT_00715090;
    FUN_0042a4c0(iVar1,1);
    FUN_0042a4c0(DAT_006b7580,1);
    FUN_0042a680(1);
    break;
  }
}
