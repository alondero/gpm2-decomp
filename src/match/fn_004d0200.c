// MATCH: exact
// Oracle function at virtual address 0x004d0200. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b47ae;
extern unsigned char DAT_006b47fa;
int FUN_00430bb0(int param_1,int param_2);
undefined1 FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);
byte * FUN_004c9950(int param_1,int param_2);

void FUN_004d0200(int param_1,int param_2,int param_3)

{
  int pp;
  int mm;
  
  *(undefined2 *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) = param_3;
  FUN_00430bb0(param_1,param_2);
  for (pp = 0; pp < 0x13; pp = pp + 1) {
    mm = FUN_004c9950(param_1,pp);
    mm = (uint)(byte)(&DAT_0069f16c)[mm + pp * 0x10 + param_1 * 0xe78];
    if ((int)*(char *)((int)&DAT_0069ced4 + pp) < mm) {
      mm = (uint)*(char *)((int)&DAT_0069ced4 + pp);
    }
    FUN_00456dc0(param_1,param_2,pp,mm,1);
    *(undefined2 *)(&DAT_006b47ae + (((&pp)[0] * 2 + param_1 * 0x1b0) + param_2 * 0x90)) = 100;
  }
}
