// MATCH: exact
// Oracle function at virtual address 0x0040b310. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_00717610;
extern int _DAT_00693210;
extern int _DAT_00693214;
int FUN_00409dc0(char param_1);
int FUN_0040b450(char param_1,undefined1 param_2);
int FUN_0040bbf0(void);
int FUN_00448530(void);
int FUN_0044a170(int param_1,byte param_2,undefined4 param_3);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450ad0(void);
int FUN_00451200(int param_1);
int FUN_004e78e0(undefined4 param_1);


void FUN_0040b310(void)

{
  DAT_006dc704 = DAT_006e8ed0;
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 8:
  case 10:
  case 0xb:
    FUN_0044a170(DAT_00717610,DAT_00717610 + -1,FUN_0040b450);
    break;
  case 6:
    DAT_00645d02 = 0;
    FUN_004e78e0(0);
    break;
  case 7:
    FUN_00451200(0x1c);
    break;
  case 9:
    FUN_00451200(0x20);
    break;
  case 0xc:
    FUN_0040bbf0();
    FUN_00448530();
    if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) != 0) {
      _DAT_00693210 = 0xfffffffd;
      _DAT_00693214 = 0xfffffffc;
    }
    else {
      _DAT_00693210 = 0xffffffff;
      _DAT_00693214 = 0xfffffffe;
    }
    FUN_0044ead0(0);
    break;
  default:
    FUN_00450ad0();
    break;
  }
}
