// MATCH: exact
// Oracle function at virtual address 0x0044b490. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_006e5740;
extern unsigned char DAT_006e5744;
extern unsigned int _DAT_006e5738;
extern unsigned int _DAT_006e5744;
extern unsigned int _DAT_006e5778;
extern unsigned int _DAT_006e5784;
extern unsigned int _DAT_006e57b8;
extern unsigned int _DAT_006e57c4;
int FUN_00406830(int param_1,byte param_2);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1,int param_2);
int FUN_00451620(int param_1,int param_2);


void FUN_0044b490(int param_1)

{
  int local_8;
  
  local_8 = 0;
  if (DAT_0069c994 == 2) {
    _DAT_006e5744 = 1;
    _DAT_006e5784 = 7;
    _DAT_006e57c4 = 7;
    _DAT_006e5738 = 0x400d;
    _DAT_006e5778 = 0x401b;
    FUN_00450010(2);
  }
  else {
    _DAT_006e5744 = 7;
    _DAT_006e5784 = 3;
    _DAT_006e57c4 = 5;
    _DAT_006e5738 = 0x401b;
    _DAT_006e5778 = 0x32;
    _DAT_006e57b8 = 0x31;
    FUN_00450270(2,0);
  }
  for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
    *(int *)(&DAT_006e5740 + local_8 * 0x40) = *(int *)(&DAT_006e5744 + local_8 * 0x40) + -1;
  }
  if (param_1 != 0) {
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
      FUN_00406830(local_8,0);
    }
    if (DAT_0069c994 == 2) {
      FUN_00451620(2,param_1);
    }
  }
}
