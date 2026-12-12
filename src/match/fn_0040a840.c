// MATCH: exact
// Oracle function at virtual address 0x0040a840. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_006ba6e8;
extern short DAT_006ba6ea;
extern short DAT_006ba6ec;
extern short DAT_006ba6ee;
extern char DAT_006dc700;
extern char DAT_006e89ef;
extern char DAT_006e8ef0;
extern int DAT_00715078;
extern int DAT_00715404;
extern int _DAT_00715400;
int FUN_0040adf0(void);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);


void FUN_0040a840(void)

{
  FUN_0040adf0();
  FUN_0044d670((int)DAT_006ba6e8,(int)DAT_006ba6ea,(int)DAT_006ba6ec - (int)DAT_006ba6e8,
               (int)DAT_006ba6ee - (int)DAT_006ba6ea);
  DAT_006ba6e8 = 0xffff;
  DAT_006ba6ec = 0xffff;
  DAT_006ba6ea = 0xffff;
  DAT_006ba6ee = 0xffff;
  DAT_006e8ef0 = DAT_006e89ef;
  DAT_006dc700 = 1;
  _DAT_00715400 = 1;
  DAT_00715404 = 9999;
  DAT_00715078 = 0;
}
