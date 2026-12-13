// MATCH: exact
// Oracle function at virtual address 0x0046f7d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_00692f74;
extern char DAT_00692f78;
extern unsigned char DAT_00692fac;
extern int DAT_006be730;
extern int DAT_006be734;
extern int DAT_00715078;
extern int DAT_00717610;
extern int DAT_00717ca4;
int FUN_0046f490(int param_1);

void FUN_0046f7d0(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = DAT_006be730;
  uVar2 = DAT_006be734;
  if (param_2 + 1 == DAT_00717ca4) {
    DAT_00717ca4 = param_1;
  }
  while (((&DAT_00692fac)[DAT_00717ca4 * 0x40] & 1) == 1) {
    DAT_00717ca4 = DAT_00717ca4 + 1;
    if (param_2 + 1 == DAT_00717ca4) {
      DAT_00717ca4 = param_1;
    }
  }
  DAT_00717610 = DAT_00717ca4;
  DAT_006be730 = *(int *)(&DAT_00692f74 + DAT_00717ca4 * 0x40) + 2;
  DAT_006be734 = *(int *)(&DAT_00692f78 + DAT_00717ca4 * 0x40) + 2;
  FUN_0046f490(DAT_00717ca4);
  DAT_006be730 = uVar1;
  DAT_006be734 = uVar2;
  DAT_00717610 = 9999;
  DAT_00715078 = 0;
}
