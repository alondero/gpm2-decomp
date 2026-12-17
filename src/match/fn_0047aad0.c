// MATCH: partial (masked 85.8%, 48 differ)
// Oracle function at virtual address 0x0047aad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069ed20;
extern char DAT_0069edb6;
extern short DAT_006ac454;
extern char DAT_006b2e30;
extern char DAT_006b2e32;
extern char DAT_006b2e34;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern char DAT_00718678;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int sprintf();


void FUN_0047aad0(void)

{
  uint uVar1;
  int local_118;
  int local_114;
  int local_10c;
  uint auStack_108 [60];
  int local_18;
  char local_14 [12];
  uint local_8;
  
  local_118 = 0;
  local_18 = 0;
  local_8 = 0;
  local_10c = 0x46;
  LoadStringA(DAT_006f7348,0x1894,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x14,0x20,0,0xdc);
  FUN_00406de0((&PTR_s_Brazil_0071e800)[DAT_006ac454],0x14,0x2e,0,100);
  LoadStringA(DAT_006f7348,0x1895,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x14,0x3c,0,0xdc);
  for (local_114 = 0; local_114 < 0x1a; local_114 = local_114 + 1) {
    if (*(short *)(&DAT_006b2e32 + local_114 * 0x1a) == DAT_006ac454) {
      local_10c = local_10c + 0xe;
      FUN_00406de0((&PTR_s_Alonso_Oil_0071e380)[*(short *)(&DAT_006b2e30 + local_114 * 0x1a)],0x14,
                   local_10c,0,0xb);
      if (*(short *)(&DAT_006b2e34 + local_114 * 0x1a) == DAT_006dc7e0) {
        FUN_00406de0(&DAT_00718678,0xb9,local_10c,0,0xb);
      }
    }
  }
  LoadStringA(DAT_006f7348,0x1896,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x14,local_10c + 0x1e,0,0xdc);
  LoadStringA(DAT_006f7348,0x1897,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x14,local_10c + 0x2c,0,0xdc);
  FUN_00405530(0x131,DAT_006be744 + 0x32,0x131,DAT_006be744 + 0xeb,0xb);
  FUN_00405530(0x132,DAT_006be744 + 0x32,0x132,DAT_006be744 + 0xeb,100);
  LoadStringA(DAT_006f7348,0x1898,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0xd7,0x20,0,0xdc);
  for (local_114 = 0; local_114 < 0x1e; local_114 = local_114 + 1) {
    if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + local_114] != -1) {
      auStack_108[local_118 * 2] = (uint)(byte)(&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + local_114];
      auStack_108[local_118 * 2 + 1] = (uint)(byte)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + local_114]
      ;
      local_118 = local_118 + 1;
    }
  }
  if (local_118 == 0) {
    LoadStringA(DAT_006f7348,0x189a,&DAT_006dace0,0xff);
    FUN_00406de0(&DAT_006dace0,0xeb,0x32,0,0xb);
  }
  else {
    local_10c = 0x28;
    do {
      local_114 = 0;
      while ((uVar1 = local_8, local_114 < local_118 && (local_18 < 0xb))) {
        if (auStack_108[local_114 * 2 + 1] == local_8) {
          local_10c = local_10c + 0xe;
          FUN_00406de0((&PTR_s_Alonso_Oil_0071e380)
                       [*(short *)(&DAT_006b2e30 + auStack_108[local_114 * 2] * 0x1a)],0xd7,
                       local_10c,0,0xb);
          local_18 = local_18 + 1;
          LoadStringA(DAT_006f7348,0x1899,&DAT_006dace0,0xff);
          sprintf(local_14,&DAT_006dace0,auStack_108[local_114 * 2 + 1]);
          FUN_00406de0(local_14,0x17c,local_10c,0,0xb);
        }
        local_114 = local_114 + 1;
      }
      local_8 = local_8 + 1;
    } while (((int)uVar1 < 0xb) || (local_18 = local_18 + 1, local_18 < 0xb));
  }
}
