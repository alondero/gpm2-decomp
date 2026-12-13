// MATCH: exact
// Oracle function at virtual address 0x0041a750. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb50;
int FUN_004417d0(uint param_1,uint param_2);

int FUN_0041a750(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_8;
  
  iVar1 = FUN_004417d0(param_1,0) - 1;
  iVar2 = FUN_004417d0(param_1,1) - 1;
  iVar3 = FUN_004417d0(param_1,2);
  local_8 = 0;
  if ((iVar1 >= 0) && ((&DAT_006adb50)[iVar1 * 0xae] == '\x01')) {
    local_8 = *(int *)(&DAT_006adb24 + iVar1 * 0xae) + (uint)local_8;
  }
  if ((iVar2 >= 0) && ((&DAT_006adb50)[iVar2 * 0xae] == '\x01')) {
    local_8 = *(int *)(&DAT_006adb24 + iVar2 * 0xae) + (uint)local_8;
  }
  if ((0 < iVar3) && ((&DAT_006adb50)[(iVar3 + -1) * 0xae] == '\x01')) {
    local_8 = *(int *)(&DAT_006adb24 + (iVar3 + -1) * 0xae) + (uint)local_8;
  }
  return local_8;
}
