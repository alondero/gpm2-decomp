// MATCH: exact
// Oracle function at virtual address 0x0044c430. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069cba4;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00411340(int param_1);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_0044c430(void)

{
  uint local_c;
  undefined4 local_8;
  
  local_c = 0;
  FUN_00411340(0);
  FUN_0044ad40(3,0xf,1);
  for (; (int)local_c < 0xd; local_c = local_c + 1) {
    local_8 = 0xb;
    if ((&DAT_0069c994)[0] == local_c) {
      local_8 = 0xdc;
    }
    if (DAT_0069cba4 == local_c) {
      local_8 = 0xe0;
    }
    FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[local_c * 0xe78] * 0x14,0x16,
                 local_c * 0x11 + 0x1e,0,local_8);
  }
}
