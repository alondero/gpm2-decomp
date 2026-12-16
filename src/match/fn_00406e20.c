// MATCH: exact
// Oracle function at virtual address 0x00406e20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_006be744;
extern char DAT_006dd4f8;
extern char DAT_006e8b00;
extern int DAT_006e8eec;
extern char DAT_006e8ef0;
extern char DAT_0071508c;
extern char DAT_007153fc;
int FUN_00407980(void);
int FUN_00408280(undefined4 param_1);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00406e20(int param_1)

{
  if (DAT_006e8ef0 != '\n') {
  }
  else {
    if ((param_1 & 8) == 0) {
      _asm test byte ptr DAT_0071508c, 8
      _asm jne skip_mode_reset
      FUN_00408280(2);
skip_mode_reset:
      ;
    }
    DAT_006e8ef0 = '\v';
    DAT_006dd4f8 = 10;
    FUN_00407980();
    DAT_006e8eec = 0;
    DAT_006be744 = 0;
    (*(unsigned char *)((char *)&DAT_007153fc + 0)) = DAT_006e8b00;
    if ((param_1 & 4) == 0) {
      FUN_0044d670(0,0,0x280,0x1cb);
    }
  }
}
