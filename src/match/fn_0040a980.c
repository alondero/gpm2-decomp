// MATCH: todo
// Oracle function at virtual address 0x0040a980. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006b9554;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00713d50;
extern unsigned char DAT_00713d54;
extern unsigned char DAT_00713d58;
extern unsigned char DAT_00713d5c;
extern unsigned int DAT_00715408;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00404210(undefined1 param_1);
int FUN_00404f90(int param_1,int param_2,int param_3,int param_4);
int FUN_00405150(int param_1,undefined4 param_2,int param_3);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_0040ada0(int param_1,int param_2,int param_3,int param_4);
int FUN_0040ae50(int param_1);

void FUN_0040a980(int param_1,int param_2,int param_3,undefined4 param_4,char *param_5)

{
  int iVar1;
  char local_58;
  int local_50;
  char local_4c [52];
  int local_18;
  char *local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_14 = param_5;
  local_10 = param_2 + 8;
  local_8 = 0;
  FUN_0040ada0(param_1,param_2,param_3 * 0x10 + param_1 + 0x14,param_2 + 200);
  DAT_006dd4f8 = 10;
  DAT_006b9554 = 0;
  for (local_18 = 0; local_18 < 0xf; local_18 = local_18 + 1) {
    *(undefined4 *)(&DAT_00713d50 + local_18 * 0x14) = 0;
    *(undefined4 *)(&DAT_00713d54 + local_18 * 0x14) = 0;
    *(undefined4 *)(&DAT_00713d58 + local_18 * 0x14) = 0;
    *(undefined4 *)(&DAT_00713d5c + local_18 * 0x14) = 0;
  }
  FUN_00404f90(param_1,param_2,param_3,param_4);
  param_2 = local_10;
  local_18 = 0;
  while (*local_14 != '@') {
    if (*local_14 == '~') {
      FUN_00405150(param_1,param_2 + -1,param_3);
      param_2 = param_2 + 10;
      local_14 = local_14 + 2;
    }
    else if (*local_14 == '\0') {
      local_14 = local_14 + 1;
    }
    else {
      *(int *)(&DAT_00713d50 + local_18 * 0x14) = param_1;
      *(int *)(&DAT_00713d54 + local_18 * 0x14) = param_2;
      *(int *)(&DAT_00713d58 + local_18 * 0x14) = param_1 + param_3 * 0x10;
      *(int *)(&DAT_00713d5c + local_18 * 0x14) = param_2 + 0xf;
      local_18 = local_18 + 1;
      local_8 = 0;
      local_58 = *local_14;
      local_50 = param_1 + 10;
      while (local_14 = local_14 + 1, local_58 != '\0') {
        if (local_58 == '&') {
          local_c = FUN_00404210(CONCAT31((int3)((uint)local_14 >> 8),*local_14));
          FUN_00405530(local_50,param_2 + 0xc,local_c + local_50,param_2 + 0xc,10);
        }
        else {
          local_4c[local_8] = local_58;
          local_8 = local_8 + 1;
          iVar1 = FUN_00404210((int)local_58);
          local_50 = local_50 + iVar1 + 1;
        }
        local_58 = *local_14;
      }
      local_4c[local_8] = '\0';
      FUN_004039a0(local_4c,param_1 + 10,param_2,7);
      param_2 = param_2 + 0x10;
    }
  }
  DAT_006b9554 = local_18 + -1;
  FUN_0040ae50(DAT_00715408);
}
