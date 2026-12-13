// MATCH: exact
// Oracle function at virtual address 0x0046d8f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0066dc37;
extern unsigned int DAT_00695f00;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_00715090;
extern unsigned char DAT_007176e0;
int FUN_00406830(int param_1,byte param_2);
int FUN_00406e20(byte param_1);
int FUN_00457870(void);
int FUN_0046dd90(int param_1,int param_2,int param_3,int param_4);
int FUN_0046e0b0(int param_1,undefined4 param_2,int param_3,int param_4);
int FUN_0046e4c0(int param_1,undefined4 param_2,int param_3,int param_4);
int FUN_0046e920(int param_1,undefined4 param_2,int param_3,int param_4);
int FUN_00473090(int param_1,int param_2,int param_3,int param_4);

void FUN_0046d8f0(void)

{
  undefined4 local_c;
  undefined4 local_8;
  
  if (DAT_007176e0 != '\0') {
    local_c = 0;
    local_8 = 0x13;
  }
  else {
    if (DAT_00695f00 == FUN_00457870) {
      local_c = 0xb;
      local_8 = 0x13;
    }
    else {
      local_c = 0;
      local_8 = 0xb;
    }
  }
  switch(DAT_00715090) {
  case 0:
    FUN_00406e20(0);
    break;
  case 1:
    FUN_0046dd90(DAT_0069c994,DAT_0069c998,local_c,local_8);
    break;
  case 2:
    FUN_0046e4c0(DAT_0069c994,DAT_0069c998,local_c,local_8);
    break;
  case 3:
    FUN_0046e920(DAT_0069c994,DAT_0069c998,local_c,local_8);
    break;
  case 4:
    FUN_0046e0b0(DAT_0069c994,DAT_0069c998,local_c,local_8);
    break;
  case 5:
    DAT_007176e0 = '\x01' - DAT_007176e0;
    if (DAT_0066dc37 != '\0') {
      FUN_00473090(DAT_00715090,DAT_00715090,DAT_007176e0,1);
    }
    else {
      FUN_00473090(DAT_00715090,DAT_00715090,DAT_007176e0,0);
    }
    FUN_00406830(DAT_00715090,0);
    break;
  }
}
