// MATCH: exact
// Oracle function at virtual address 0x00473090. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_00692f90;
extern char DAT_00692f94;
extern char DAT_006e5740;
extern char DAT_006e5744;
extern char DAT_006e8ef0;

void FUN_00473090(int param_1,int param_2,uint param_3,int param_4)

{
  struct frame {
    int index;
    int width;
  } f;

  f.index = param_1;
  f.width = 0x59;
  switch (param_4) {
  case 0:
    f.width = 0x59;
    break;
  case 1:
    f.width = 0xb;
    break;
  case 2:
    f.width = 1;
    break;
  }
  if (DAT_006e8ef0 == 10) {
    for (; f.index <= param_2; f.index++) {
      *(uint *)(&DAT_006e5744 + f.index * 0x40) = ((param_3 < 1) ? 0 : 2) + f.width;
      *(int *)(&DAT_006e5740 + f.index * 0x40) = *(int *)(&DAT_006e5744 + f.index * 0x40) + -1;
    }
  }
  else {
    for (; f.index <= param_2; f.index++) {
      *(uint *)(&DAT_00692f94 + f.index * 0x40) = ((param_3 < 1) ? 0 : 2) + f.width;
      *(int *)(&DAT_00692f90 + f.index * 0x40) = *(int *)(&DAT_00692f94 + f.index * 0x40) + -1;
    }
  }
}
