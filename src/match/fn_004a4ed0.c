// MATCH: exact
// Oracle function at virtual address 0x004a4ed0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069f2a1;
extern unsigned char DAT_00718b24;
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_004a5000(void);
int FUN_004a5140(void);
int FUN_004a5360(void);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_004a4ed0(void)

{
  undefined4 local_10;
  int local_c;
  int local_8;
  
  local_8 = 0;
  for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
    if ((&DAT_0069f2a1)[local_c * 0xe78] != '\0') {
      local_8 = local_8 + 1;
    }
  }
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    local_10 = 0xc;
    if (local_8 == 0) {
      local_10 = 0xb;
    }
    FUN_00506c40(0x1d,0,0xfe,0,&local_10,4);
  }
  if (local_8 == 0) {
    FUN_004a5360();
  }
  else {
    FUN_0044e0e0(FUN_004a5000,FUN_004a5140,FUN_00407550);
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    }
    else {
      FUN_0044e240(0,&DAT_00718b24,0x23a,0x199,2,0x400d,1,5,0);
    }
    FUN_0044ead0(0);
  }
}
