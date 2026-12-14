// MATCH: exact
// Oracle function at virtual address 0x004f07e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);

undefined4 FUN_004f09e0(undefined4 param_1,undefined4 param_2,int param_3)

{
  struct {
    char *high_message;
    char *high_title;
    char *low_message;
    char *low_title;
  } local;
  
  if (param_3 < 0x10) {
    LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
    local.low_title = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x3aab,&DAT_006dace0,0xff);
    local.low_message = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,local.low_message,local.low_title,0);
  }
  else {
    if (0x30 < param_3) {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      local.high_title = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x270c,&DAT_006dace0,0xff);
      local.high_message = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,local.high_message,local.high_title,0);
    }
    else {
      return 1;
    }
  }
  return 0;
}
