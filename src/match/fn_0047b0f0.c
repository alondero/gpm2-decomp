// MATCH: exact
// Oracle function at virtual address 0x0047b0f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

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

extern char DAT_0069ed00;
extern char DAT_0069ed1e;
extern char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_0069edf2;
extern char DAT_006b2e30;
extern char DAT_006b2e34;
extern char DAT_006b2e36;
extern char DAT_006b2e42;
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int memcpy();

void FUN_0047b0f0(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  undefined1 local_1c [28];
  
  (&DAT_0069ed20)[param_2 * 0xe78 + param_3] = (undefined1)param_1;
  *(int *)(&DAT_0069ed3e + param_3 * 4 + param_2 * 0xe78) = param_4;
  (&DAT_0069edb6)[param_2 * 0xe78 + param_3] = (undefined1)param_5;
  (&DAT_0069edd4)[param_2 * 0xe78 + param_3] = (undefined1)param_5;
  (&DAT_0069edf2)[param_2 * 0xe78 + param_3] = 0;
  (&DAT_0069ed1e)[param_2 * 0xe78]++;

  *(int *)(&DAT_0069ed00 + param_2 * 0xe78) = *(int *)(&DAT_0069ed00 + param_2 * 0xe78) + param_4;
  *(short *)(&DAT_006b2e34 + param_1 * 0x1a) = (short)param_2;
  *(int *)(&DAT_006b2e36 + param_1 * 0x1a) = *(int *)(&DAT_006b2e36 + param_1 * 0x1a) + param_4;
  *(int *)(&DAT_006b2e42 + param_1 * 0x1a) = *(int *)(&DAT_006b2e42 + param_1 * 0x1a) - param_4;
  local_1c[0] = (undefined1)param_1;
  memcpy(local_1c + 2,&DAT_006b2e30 + param_1 * 0x1a,0x1a);
  FUN_00506c40(0x4e,0,0xfe,0,local_1c,0x1c);
  FUN_004de2e0(param_2,0,3,param_1,param_3,param_4,param_5);
}
