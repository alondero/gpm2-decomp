// MATCH: exact
// Oracle function at virtual address 0x00459650. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned short DAT_0069cefc;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_006b4794;
extern unsigned char DAT_006b9560;
extern int DAT_006f7344;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_00459650(unsigned int param_1,int param_2)

{
  int local_4c [18];
  
  local_4c[9] = 0x87;
  local_4c[10] = 300;
  local_4c[0xb] = 0x1d1;
  local_4c[0xc] = 0x87;
  local_4c[0xd] = 300;
  local_4c[0xe] = 0x1d1;
  local_4c[0xf] = 0x87;
  local_4c[0x10] = 300;
  local_4c[0x11] = 0x1d1;
  local_4c[0] = 0x78;
  local_4c[1] = 0x78;
  local_4c[2] = 0x78;
  local_4c[3] = 0xd7;
  local_4c[4] = 0xd7;
  local_4c[5] = 0xd7;
  local_4c[6] = 0x136;
  local_4c[7] = 0x136;
  local_4c[8] = 0x136;
  FUN_0049d850(local_4c[param_1 + 9] + -0x29,local_4c[param_1] + 2,0x28,0x28);
  if ((&DAT_0069f050)[DAT_0069c994 * 0xe78 + param_1] != '\0') {
    if (((&DAT_0069f050)[DAT_0069c994 * 0xe78 + param_1] != '\0') &&
       ((1 << param_1 &
        (uint)*(ushort *)(&DAT_006b4794 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0)) != 0)) {
      FUN_004091c0(1,local_4c[param_1 + 9] + -0x29,local_4c[param_1] + 2,0x28,0x24,&DAT_006b9560);
    }
    else {
      FUN_004091c0(0,local_4c[param_1 + 9] + -0x29,local_4c[param_1] + 2,0x28,0x24,&DAT_006b9560);
    }
  }
  if (DAT_0069cefc & 1 << param_1) {
    FUN_004091c0(3,local_4c[param_1 + 9] + 0x41,local_4c[param_1] + 2,0x28,0x2c,DAT_006f7344 + 15000
                );
  }
  else {
    FUN_0049d850(local_4c[param_1 + 9] + 0x41,local_4c[param_1] + 2,0x26,0x28);
  }
  if (param_2 != 0) {
    FUN_0044d6a0(local_4c[param_1 + 9] + -0x28,local_4c[param_1] + 2,0xbe,0x46);
  }
}
