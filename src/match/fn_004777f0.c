// MATCH: partial (masked 86.0%, 30 differ)
// Oracle function at virtual address 0x004777f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#define rand rand_hidden
#include <windows.h>
#undef qsort
#undef rand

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

extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f626;
extern unsigned char DAT_006dfa4e;
undefined4 FUN_00511610();
int qsort();
int rand();

undefined4 FUN_004777f0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int local_c0;
  unsigned char acStack_bc [28];
  int local_a0;
  int local_9c;
  int local_98 [37];
  
  local_98[0] = 10;
  local_98[1] = 0x23;
  local_98[2] = 0x3c;
  local_98[3] = 0x50;
  local_98[4] = 0x5f;
  local_98[5] = 100;
  local_98[6] = 7;
  local_98[7] = 0x1e;
  local_98[8] = 0x2d;
  local_98[9] = 0x41;
  local_98[10] = 0x50;
  local_98[0xb] = 0x5a;
  local_98[0xc] = 6;
  local_98[0xd] = 0x19;
  local_98[0xe] = 0x23;
  local_98[0xf] = 0x32;
  local_98[0x10] = 0x41;
  local_98[0x11] = 0x50;
  local_98[0x12] = 4;
  local_98[0x13] = 0xf;
  local_98[0x14] = 0x19;
  local_98[0x15] = 0x23;
  local_98[0x16] = 0x32;
  local_98[0x17] = 0x46;
  local_98[0x18] = 2;
  local_98[0x19] = 10;
  local_98[0x1a] = 0xf;
  local_98[0x1b] = 0x19;
  local_98[0x1c] = 0x28;
  local_98[0x1d] = 0x3c;
  local_98[0x1e] = 1;
  local_98[0x1f] = 2;
  local_98[0x20] = 5;
  local_98[0x21] = 0xf;
  local_98[0x22] = 0x1e;
  local_98[0x23] = 0x32;
  for (local_a0 = 0; local_a0 < 5; local_a0 = local_a0 + 1) {
    acStack_bc[local_a0 * 6] = (char)local_a0;
    *(int *)((int)&local_c0 + local_a0 * 6) = 10 - *(short *)(&DAT_006dfa4e + local_a0 * 0x24);
  }
  qsort(&local_c0,5,6,(void *)FUN_00511610);
  for (local_98[0x24] = 0;
      (iVar2 = local_98[0x24], local_98[0x24] < 5 &&
      (acStack_bc[local_98[0x24] * 6] != (&DAT_0069eb50)[param_1 * 0xe78]));
      local_98[0x24] = local_98[0x24] + 1) {
  }
  for (local_9c = 0;
      (iVar1 = local_9c, local_9c < 5 &&
      (acStack_bc[local_9c * 6] != (&DAT_0069eb50)[param_2 * 0xe78])); local_9c = local_9c + 1) {
  }
  if ((1 << ((byte)param_2 & 0x1f) & (uint)*(ushort *)(&DAT_0069f626 + param_1 * 0xe78)) == 0) {
    iVar4 = rand();
    if ((iVar4 * 100) / 0x7fff < local_98[iVar2 * 6 + iVar1]) {
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}
