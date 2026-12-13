// MATCH: exact
// Oracle function at virtual address 0x004de950. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069cf0c;
extern unsigned short DAT_0069cf0e;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned char DAT_0071a8c8;
extern unsigned char DAT_0071a8cc;
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_004508b0(void);
int FUN_004deaa0(void);
int FUN_004ded40(void);

void FUN_004de950(void)

{
  int local_4c;
  undefined4 local_48 [17];
  
  local_4c = 0;
  local_48[0] = 0x31;
  local_48[1] = 0x32;
  local_48[2] = 0x33;
  local_48[3] = 0x34;
  local_48[4] = 0x35;
  local_48[5] = 0x36;
  local_48[6] = 0x37;
  local_48[7] = 0x38;
  local_48[8] = 0x39;
  local_48[9] = 0x30;
  local_48[10] = 0x71;
  local_48[0xb] = 0x77;
  local_48[0xc] = 0x65;
  local_48[0xd] = 0x72;
  local_48[0xe] = 0x74;
  local_48[0xf] = 0x79;
  local_48[0x10] = 0x75;
  DAT_006dc704 = DAT_006e8ed0;
  FUN_0044e0e0(FUN_004deaa0,FUN_004ded40,FUN_0040bd00);
  FUN_0044e240(0,&DAT_0071a8c8,0x23a,0x199,0,0x400d,0,1,0);
  for (local_4c = 0; local_4c < (int)(uint)DAT_0069cf0c; local_4c = local_4c + 1) {
    FUN_0044e240((int)(short)(&DAT_0069cf0e)[local_4c],&DAT_0071a8cc,0x2a,local_4c * 0x14 + 0x6c,1,
                 local_48[local_4c],0,0x55,0x8000);
  }
  FUN_004508b0();
  FUN_0044ead0(0);
}
