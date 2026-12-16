// MATCH: exact
// Oracle function at virtual address 0x0041aef0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00412a40(void);
int FUN_0041ac80(int param_1,int param_2);
int FUN_0044fe20(int param_1,int param_2);
int FUN_0044fe90(int param_1,int param_2);
int FUN_00450ad0(void);

void FUN_0041aef0(void)

{
  int local_c;
  int local_8;
  
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    FUN_00412a40();
    break;
  case 2:
    if (DAT_006e8ef0 == '\n') {
      local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (local_8 > 0x64) {
      FUN_00450ad0();
    }
    else {
      if (DAT_0069c994 >= 10) {
        DAT_0069c994 = DAT_0069c994 + -10;
        if (DAT_0069c994 == 0) {
          FUN_0044fe20(2,1);
        }
        FUN_0041ac80(1,1);
      }
      FUN_0044fe90(3,1);
    }
    break;
  case 3:
    if (DAT_006e8ef0 == '\n') {
      local_c = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      local_c = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (local_c > 0x64) {
      FUN_00450ad0();
    }
    else {
      if (DAT_0069c994 < DAT_0069c998 + -10) {
        DAT_0069c994 = DAT_0069c994 + 10;
        if (DAT_0069c994 + 10 >= DAT_0069c998) {
          FUN_0044fe20(3,1);
        }
        FUN_0041ac80(1,1);
      }
      FUN_0044fe90(2,1);
    }
    break;
  default:
    FUN_00450ad0();
    break;
  }
}
