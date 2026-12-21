// MATCH: partial (masked 84.7%, 43 differ)
// Oracle function at virtual address 0x0046e4c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006b2254;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00406e20(int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
undefined4 FUN_0045bae0();
undefined4 FUN_0045c000(unsigned int param_1,int param_2);
int FUN_0046daa0(int param_1,int param_2);
undefined4 FUN_0046db80(int param_1,int param_2,uint param_3);
int FUN_0046e810(int param_1,int param_2);
undefined4 FUN_0046e8c0(undefined4 param_1,undefined4 param_2,int param_3);
int FUN_0046ec20();
char *FUN_004a6370(int param_1);
int FUN_004c9950(int param_1,int param_2);
int sprintf();

void FUN_0046e4c0(int param_1,undefined4 param_2,int param_3,int param_4)

{
  short iVar1;
  undefined4 uVar2;
  int local_134;
  int local_130;
  int local_12c;
  int local_124;
  char local_120 [200];
  int local_58;
  int local_54;
  uint auStack_50 [19];
  
  local_130 = 0;
  local_12c = 0;
  for (local_134 = param_3; local_134 < param_4; local_134 = local_134 + 1) {
    iVar1 = FUN_0046e8c0(param_1,param_2,local_134);
    if (iVar1 != 0) {
      local_58 = 0x7fff;
      local_54 = FUN_004c9950(param_1,local_134);
      for (local_124 = 0; local_124 <= local_54; local_124 = local_124 + 1) {
        if (*(short *)(&DAT_006b2254 + (local_134 * 0x10 + local_124) * 6) <= local_58) {
          local_58 = (int)*(short *)(&DAT_006b2254 +
                                    (local_134 * 0x10 +
                                    (uint)(byte)(&DAT_0069f16c)
                                                [local_124 + local_134 * 0x10 + param_1 * 0xe78]) *
                                    6);
          auStack_50[local_134] =
               (uint)(char)(&DAT_0069f16c)[local_124 + local_134 * param_1 + 0x10 * 0xe78];
        }
      }
      local_130 = local_130 +
                  *(int *)(&DAT_006b2250 + (auStack_50[local_134] + local_134 * 0x10) * 6);
      local_12c = local_12c + 10;
    }
  }
  iVar1 = FUN_0046db80(param_1,local_12c,local_130);
  if (iVar1 != 0) {
    LoadStringA(DAT_006f7348,0x2718,&DAT_006dace0,0xff);
    uVar2 = FUN_004a6370(local_130);
    sprintf(local_120,&DAT_006dace0,uVar2);
    LoadStringA(DAT_006f7348,0x26fa,&DAT_006e8a00,0xff);
    iVar1 = FUN_0044d760(DAT_006e932c,local_120,&DAT_006e8a00,1);
    if (iVar1 == 1) {
      for (local_134 = param_3; local_134 < param_4; local_134 = local_134 + 1) {
        iVar1 = FUN_0046e8c0(param_1,param_2,local_134);
        if (iVar1 != 0) {
          iVar1 = FUN_0045bae0(param_1,param_2,local_134,auStack_50[local_134],0);
          if (iVar1 == 0) {
            iVar1 = FUN_0045c000(param_1,(&DAT_0069f16c)
                                         [local_124 + local_134 * 0x10 + param_1 * 0xe78]);
            if (iVar1 != 0) {
              iVar1 = FUN_0046e810(param_1,local_134,0);
              FUN_0045bae0(param_1,param_2,local_134,
                           (&DAT_0069f16c)[local_134 * 0x10 + iVar1 + param_1 * 0xe78]);
            }
          }
        }
      }
      FUN_0046daa0(param_1,param_2);
      FUN_00406e20(4);
      FUN_0046ec20();
    }
  }
}
