// MATCH: exact
// Oracle function at virtual address 0x00416ce0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ee;
extern char DAT_00692f9c;
extern unsigned char DAT_006b756c;
extern char DAT_006e574c;
extern int DAT_006e8b04;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00406e20(byte param_1);
int FUN_004148b0(void);
int FUN_00416b90(int param_1,int param_2);
int FUN_00416e20(void);
int FUN_0044ead0(undefined4 param_1);

void FUN_00416ce0(void)

{
  uint local_8;
  
  switch (DAT_00715090) {
  case 0:
    FUN_00406e20(0);
    FUN_004148b0();
    FUN_00416e20();
    FUN_0044ead0(0);
    break;
  case 1:
    FUN_00406e20(0);
    DAT_006e8b04 = (uint)DAT_006b756c;
    if (DAT_0057b2ee != 0) {
      FUN_0044ead0(0);
    }
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      local_8 = *(uint *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      local_8 = *(uint *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (DAT_006e8b04 != local_8) {
      FUN_00416b90(DAT_006e8b04,0);
      if (DAT_006e8ef0 == '\n') {
        DAT_006e8b04 = *(uint *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        DAT_006e8b04 = *(uint *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      FUN_00416b90(DAT_006e8b04,1);
    }
    break;
  }
}
