// MATCH: exact
// Oracle function at virtual address 0x00448770. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00647457;
extern unsigned int DAT_00697434;
extern unsigned char DAT_00715080;
extern char s_dumgame_pcx_00717350[];
int FUN_00406e20(byte param_1);
int FUN_00407550(void);
int FUN_0040b0a0(void);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0042bf40(void);
int FUN_00448530(void);
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_004875a0(void);
int FUN_004a2100(code *param_1);

void FUN_00448770(void)

{
  if (DAT_00697434 == 1) {
    FUN_00406e20(0);
    FUN_004875a0();
    DAT_00647457 = 0;
    FUN_00482840(0xffff,1);
  }
  else {
    if (DAT_00697434 == 3) {
      FUN_004a2100(FUN_00407550);
      FUN_00411d80(s_dumgame_pcx_00717350,0x104);
      FUN_0042bf40();
    }
    FUN_00406e20(4);
    DAT_00715080 = 0xff;
    FUN_0040b0a0();
    FUN_00448530();
  }
}
