// MATCH: partial (masked 86.5%, 19 differ)
// Oracle function at virtual address 0x004aae80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern int DAT_00638ba8;
extern short DAT_006b1ca0;
extern short DAT_006b1ca8;
extern short DAT_006b1caa;
extern short DAT_006b1cac;
extern char DAT_006b1cb0;
extern short DAT_006b1fac;
undefined4 * FUN_004aad90(undefined4 *param_1);
undefined4 FUN_004c32f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);

void FUN_004aae80(void)

{
  int iVar2;
  undefined1 local_ec [28];
  int local_d0;
  int local_cc;
  int local_c8 [39];
  undefined4 local_2c [2];
  short local_24;
  short local_22;
  short local_20;
  int local_10;
  int local_c;
  int local_8;
  
  *(_copy_26 *)(local_2c) = *(_copy_26 *)((undefined4 *)FUN_004aad90(local_ec));
  local_10 = (int)DAT_006b1fac;
  local_8 = 0;
  for (local_d0 = 0; local_d0 < DAT_006b1fac; local_d0 = local_d0 + 1) {
    iVar2 = FUN_004c32f0(0,(int)(short)(&DAT_006b1ca8)[local_d0 * 0xd],
                         (int)(short)(&DAT_006b1caa)[local_d0 * 0xd],
                         (int)(short)(&DAT_006b1cac)[local_d0 * 0xd],0,(int)local_24,(int)local_22,
                         (int)local_20);
    if (iVar2 != 0) {
      local_8 = local_8 + 1;
    }
  }
  if (local_8 <= 3) {
    for (local_d0 = 0; local_d0 < (local_8 + 0); local_d0 = local_d0 + 1) {
      local_c8[local_d0] = local_10 - (local_8 - local_d0);
    }
  }
  else {
    for (local_d0 = 0; local_d0 < local_8; local_d0 = local_d0 + 1) {
      local_c8[local_d0 + 3] = local_10 - (local_8 - local_d0);
    }
    local_c8[0] = local_10 + -3;
    local_c8[1] = local_10 + -2;
    local_c8[2] = local_10 + -1;
  }
  for (local_cc = 0; local_cc < local_8; local_cc = local_cc + 1) {
    local_c = (int)(short)(&DAT_006b1ca0)[local_c8[local_cc] * 0xd];
    if (local_cc < 3) {
      (DAT_006b1fac)--;
      *(undefined2 *)(&DAT_006b1cb0 + local_c8[local_cc] * 0x1a) = 0;
      *(char *)(local_c * 0x606 + 0x514 + DAT_00638ba8) =
           *(byte *)(local_c * 0x606 + 0x514 + DAT_00638ba8) + '\x14';
    }
  }
}
