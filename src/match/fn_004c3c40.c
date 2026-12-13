// MATCH: exact
// Oracle function at virtual address 0x004c3c40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>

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

extern unsigned char DAT_005ca008;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca181;
extern unsigned char DAT_005ca182;
extern unsigned char DAT_005ca184;
extern unsigned char DAT_0069eb3b;
extern unsigned int _DAT_005ca098;


void FUN_004c3c40(undefined1 param_1,byte param_2,undefined1 param_3,...)

{
  struct {
    byte local_14;
    va_list local_10;
    uint uVar2;
    int iVar1;
  } s;
  
  s.local_14 = 0;
  s.uVar2 = (uint)DAT_005ca008;
  if ((&DAT_0069eb3b)[(uint)param_2 * 0xe78] != '') {
  }
  else {
    (&DAT_005ca180)[s.uVar2 * 0x2c] = param_1;
    (&DAT_005ca181)[s.uVar2 * 0x2c] = param_2;
    (&DAT_005ca182)[s.uVar2 * 0x2c] = param_3;
    va_start(s.local_10,param_3);
    do {
      s.iVar1 = va_arg(s.local_10,int);
      *(int *)(&DAT_005ca184 + (uint)s.local_14 * 4 + s.uVar2 * 0x2c) = s.iVar1;
      s.local_14++;
    } while ((s.iVar1 != -1) && ((uint)s.local_14 < 10));
    va_end(s.local_10);
    _DAT_005ca098 = _DAT_005ca098 + 1;
    DAT_005ca008++;
  }
}
