// MATCH: exact
// Oracle function at virtual address 0x00409cf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00692fac;
extern unsigned char DAT_006dc700;
extern unsigned char DAT_006e89ef;
extern char DAT_006e8ef0;
extern char DAT_00715074;
extern int DAT_00715404;
extern int DAT_00715408;
undefined4 FUN_00409c50(void);
int FUN_0040a8e0(void);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00451550(void);

void FUN_00409cf0(char param_1)

{
  if (!(((DAT_006e8ef0 == '\v') || (DAT_006e8ef0 == '\x02')) && ((DAT_00692fac & 1) != 1))) {
  }
  else {
    DAT_006dc700 = 0;
    FUN_00451550();
    if (param_1 == '\0') {
      DAT_00715074 = FUN_00409c50();
    }
    else {
      DAT_00715074 = param_1;
    }
    if (DAT_00715074 == '\0') {
    }
    else {
      DAT_00715404 = 9999;
      DAT_00715408 = 9999;
      if (DAT_006e8ef0 != '\x02') {
        DAT_006e89ef = DAT_006e8ef0;
      }
      DAT_006e8ef0 = '\x02';
      FUN_0040a8e0();
      FUN_0044d670(0,0x14,0x280,0xdc);
    }
  }
}
