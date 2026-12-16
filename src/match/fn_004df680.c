// MATCH: exact
// Oracle function at virtual address 0x004df680. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern int DAT_0069c994;
extern short DAT_0069eb24;
extern unsigned char DAT_006adb1e;
extern int DAT_00717610;
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_0044fe90(int param_1,int param_2);
int FUN_004c3df0(void);
int FUN_004d71a0(void);
int FUN_004e2cc0(void);
int FUN_004e8400(void);

void FUN_004df680(void)

{
  uint local_8;
  
  local_8 = DAT_006adb1e - 1;
  if ((DAT_0069eb24 == 0) && (DAT_00645d02 == 10)) {
    local_8 = local_8 + 1;
  }
  switch(DAT_00717610) {
  case 0:
    break;
  case 1:
    if (DAT_00645d02 == 10) {
      FUN_004c3df0();
    }
    else if (DAT_00645d02 == 0) {
      FUN_004d71a0();
    }
    else {
      FUN_004e8400();
    }
    break;
  case 2:
    FUN_004e2cc0();
    break;
  case 3:
    DAT_0069c994 = DAT_0069c994 + 1;
    if ((int)local_8 <= DAT_0069c994 + 0) {
      FUN_0044fe20(3,0);
    }
    FUN_0044fe90(4,0);
    FUN_0044ead0(0);
    break;
  case 4:
    DAT_0069c994 = DAT_0069c994 + -1;
    if (DAT_0069c994 == 0) {
      FUN_0044fe20(4,0);
    }
    FUN_0044fe90(3,0);
    FUN_0044ead0(0);
    break;
  }
}
