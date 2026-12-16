// MATCH: exact
// Oracle function at virtual address 0x0043ebd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb2b;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0043ebd0(int param_1,int param_2)

{
  struct frame {
    int ypos;
    int xpos;
    int xhigh;
    int xlow;
  } f;
  
  f.xlow = 0x9a;
  f.xhigh = 0x171;
  f.ypos = param_1 * 0x14 + 0x34;
  if (param_1 < 6) {
    f.xpos = f.xlow;
  }
  else {
    f.xpos = f.xhigh;
    f.ypos = f.ypos - 0x78;
  }
  if (param_2 != 0) {
    FUN_00409ad0(f.xpos + DAT_006e8eec,f.ypos + DAT_006be744,0x4b,0x10,0x400);
  }
  FUN_00406de0((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[param_1 + DAT_0069c998 * 0xae]],
               f.xpos,f.ypos,0,0xdc);
  if (param_2 != 0) {
    FUN_0044d6a0(f.xpos + DAT_006e8eec,f.ypos + DAT_006be744,0x50,0x10);
  }
}
