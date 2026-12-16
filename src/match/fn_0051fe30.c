// MATCH: partial (masked 87.4%, 45 differ)
// Oracle function at virtual address 0x0051fe30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3e1;
extern unsigned char DAT_0066d3e2;
extern unsigned char DAT_0066d3e4;
extern unsigned char DAT_0066d3e6;
extern unsigned char DAT_0066d3e8;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069ec11;
extern unsigned char DAT_0069ec12;
extern unsigned char DAT_006dace0;
extern unsigned short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071c2e8;
extern unsigned char DAT_0071c2ec;
extern char s___2d___2d___3d_0071c2f8[];
extern char s_______0071c2f0[];
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
int sprintf();
int strcpy();

void FUN_0051fe30(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int local_1dc;
  char local_1d8;
  undefined4 local_1d7 [33];
  undefined4 local_150;
  int local_14c;
  int local_148;
  char local_144 [320];
  
  local_150 = 0x20;
  local_148 = 0;
  local_1d8 = '\0';
  puVar3 = local_1d7;
  for (iVar2 = 0x21; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  local_14c = 0x5a;
  FUN_0040bd30(0x54);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x2348,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x20,0x41,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x2349,&DAT_006dace0,0xff);
  local_150 = FUN_004039a0(&DAT_006dace0,0x20,local_14c,0);
  if ((&DAT_0069ec12)[DAT_006dc7e0 * 0xe78] != '\0') {
    LoadStringA(DAT_006f7348,0x234a,&DAT_006dace0,0xff);
    strcpy(&local_1d8,&DAT_006dace0);
  }
  for (local_1dc = 0; local_1dc < 6; local_1dc = local_1dc + 1) {
    if ((1 << ((byte)local_1dc & 0x1f) & (uint)(byte)(&DAT_0066d3e1)[DAT_006dc7e0 * 10]) != 0) {
      LoadStringA(DAT_006f7348,local_1dc + 0x234b,&DAT_006dace0,0xff);
      sprintf(local_144,&DAT_006dace0,&local_1d8);
      (&DAT_0069ec11)[DAT_006dc7e0 * 0xe78] =
           (&DAT_0069ec11)[DAT_006dc7e0 * 0xe78] | (byte)(1 << ((byte)local_1dc & 0x1f));
      if (local_148 == 1) {
        local_14c = local_14c + 0x10;
        LoadStringA(DAT_006f7348,0x2352,&DAT_006e8a00,0xff);
        local_150 = FUN_004039a0(&DAT_006e8a00,0x20,local_14c,0);
      }
      local_150 = FUN_004039a0(local_144,local_150,local_14c,0);
      local_148 = local_148 + 1;
    }
  }
  if ((&DAT_0066d3e1)[DAT_006dc7e0 * 10] == '\0') {
    LoadStringA(DAT_006f7348,0x2353,&DAT_006dace0,0xff);
    local_150 = FUN_004039a0(&DAT_006dace0,local_150,local_14c,0);
  }
  local_150 = FUN_004039a0(&DAT_0071c2e8,local_150,local_14c,0);
  local_14c = local_14c + 0x20;
  for (local_1dc = 0; local_1dc < 4; local_1dc = local_1dc + 1) {
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x2354,&DAT_006dace0,0xff);
    local_150 = FUN_004039a0(&DAT_006dace0,0x20,local_14c,0);
    DAT_006dd4f8 = 0xb;
    uVar1 = FUN_004087b0((&DAT_0066d3e2)[local_1dc * 10],local_150,local_14c,0);
    local_150 = FUN_004039a0(uVar1);
    local_150 = FUN_004039a0(&DAT_0071c2ec,local_150,local_14c,0);
    DAT_006dd4f8 = 0xdc;
    local_150 = FUN_004039a0(&DAT_0069e0f0 +
                             (uint)(byte)(&DAT_0069eb30)
                                         [(uint)(byte)(&DAT_0066d3e0)[local_1dc * 10] * 0xe78] *
                             0x14,local_150,local_14c,0);
    local_14c = local_14c + 0x10;
    LoadStringA(DAT_006f7348,0x2355,&DAT_006dace0,0xff);
    local_150 = FUN_004039a0(&DAT_006dace0,0x20,local_14c,0);
    DAT_006dd4f8 = 0xb;
    if (*(short *)(&DAT_0066d3e4 + local_1dc * 10) == 9999) {
      sprintf(local_144,s_______0071c2f0);
    }
    else {
      sprintf(local_144,s___2d___2d___3d_0071c2f8,(uint)*(ushort *)(&DAT_0066d3e4 + local_1dc * 10),
              (uint)*(ushort *)(&DAT_0066d3e6 + local_1dc * 10),
              (uint)*(ushort *)(&DAT_0066d3e8 + local_1dc * 10));
    }
    FUN_004039a0(local_144,local_150,local_14c,0);
    if (local_1dc == 0) {
      DAT_006dd4f8 = 100;
      local_14c = local_14c + 0x20;
      LoadStringA(DAT_006f7348,0x2356,&DAT_006dace0,0xff);
      FUN_004039a0(&DAT_006dace0,0x20,local_14c,0);
    }
    local_14c = local_14c + 0x10;
  }
}
