// MATCH: partial (masked 84.0%, 35 differ)
// Oracle function at virtual address 0x00416180. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e574c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0();
undefined * FUN_004087b0(int param_1);
undefined4 FUN_0042af30(uint param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00416180(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint local_20;
  int local_18;
  undefined4 local_10 [3];
  
  local_18 = 0;
  local_10[0] = 0xb4;
  local_10[1] = 0x140;
  local_10[2] = 0x1cc;
  FUN_0044ad40(4,DAT_00715088 + -1,1);
  LoadStringA(DAT_006f7348,0x2203,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x14,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x134,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0xb4,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x135,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x140,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x136,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x1cc,0x24,0,0xdc);
  for (; local_18 < DAT_00715088 + -4; local_18 = local_18 + 1) {
    uVar1 = *(uint *)(&DAT_006e574c + (local_18 + 4) * 0x40);
    if (DAT_006b7588 == uVar1) {
      DAT_006dd4f8 = 'd';
    }
    else {
      DAT_006dd4f8 = -0x24;
    }
    FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[uVar1 * 0xe78] * 0x14,0x14,
                 (&DAT_006e5728)[(local_18 + 4) * 0x10] - DAT_006be744,0,(int)DAT_006dd4f8);
    for (local_20 = 0; (int)local_20 < 3; local_20 = local_20 + 1) {
      if ((DAT_006b7575 == local_20) && (DAT_006b7588 == uVar1)) {
        DAT_006dd4f8 = -0x24;
      }
      else {
        DAT_006dd4f8 = '\v';
      }
      iVar2 = FUN_004417d0(uVar1,local_20);
      iVar2 = iVar2 + -1;
      if (-1 < iVar2) {
        iVar3 = FUN_0042af30(iVar2);
        if (iVar3 != 0) {
          DAT_006dd4f8 = -0x20;
        }
      }
      if (iVar2 < 0) {
        LoadStringA(DAT_006f7348,0x125c,&DAT_006dace0,0xff);
        FUN_00406de0(&DAT_006dace0,local_10[local_20],
                     (&DAT_006e5728)[(local_18 + 4) * 0x10] - DAT_006be744,0,(int)DAT_006dd4f8);
      }
      else {
        uVar4 = FUN_004087b0(iVar2,local_10[local_20],
                             (&DAT_006e5728)[(local_18 + 4) * 0x10] - DAT_006be744,0,
                             (int)DAT_006dd4f8);
        FUN_00406de0(uVar4);
      }
    }
  }
}
