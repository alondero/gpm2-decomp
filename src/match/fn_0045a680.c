// MATCH: partial (masked 85.4%, 51 differ)
// Oracle function at virtual address 0x0045a680. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern int DAT_006909e0;
extern int DAT_0069c99c;
extern char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern char DAT_006b2250;
extern char DAT_006b9560;
extern short DAT_006dc7e0;
extern int DAT_006f7344;
extern char DAT_007153fc;
extern char DAT_007176c8;
extern char s_part_part_d_edy_00717974[];
extern char s_shelves_pcx_00717968[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00409670(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0045b1e0(uint param_1);
int sprintf();

void FUN_0045a680(void)

{
  int iVar1;

  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 local_88;
  uint local_80;
  uint local_7c;
  undefined4 local_78;
  byte local_5c [84];
  byte *local_8;
  
  local_88 = 0;
  local_7c = 0;
  bVar1 = false;
  local_8 = &DAT_0069f16c + DAT_0069c99c * 0x10 + DAT_006dc7e0 * 0xe78;
  local_5c[0x10] = 3;
  local_5c[0x11] = 3;
  local_5c[0x12] = 3;
  local_5c[0x13] = 3;
  local_5c[0x14] = 4;
  local_5c[0x15] = 4;
  local_5c[0x16] = 4;
  local_5c[0x17] = 4;
  local_5c[0x18] = 4;
  local_5c[0x19] = 4;
  local_5c[0x1a] = 4;
  local_5c[0x1b] = 4;
  local_5c[0x1c] = 4;
  local_5c[0x1d] = 4;
  local_5c[0x1e] = 4;
  local_5c[0x1f] = 4;
  local_5c[0] = 4;
  local_5c[1] = 4;
  local_5c[2] = 4;
  local_5c[3] = 4;
  local_5c[4] = 5;
  local_5c[5] = 5;
  local_5c[6] = 5;
  local_5c[7] = 5;
  local_5c[8] = 6;
  local_5c[9] = 6;
  local_5c[10] = 6;
  local_5c[0xb] = 6;
  local_5c[0xc] = 6;
  local_5c[0xd] = 6;
  local_5c[0xe] = 6;
  local_5c[0xf] = 6;
  FUN_00411d80(s_shelves_pcx_00717968,0x34);
  if ((DAT_00645d02 != 5) && (DAT_00645d02 != 7)) {
    DAT_007153fc = 1;
  }
  sprintf((char *)(local_5c + 0x20),s_part_part_d_edy_00717974,DAT_0069c99c);
  FUN_00403340(local_5c + 0x20,DAT_006f7344,0xa500);
  for (; (int)local_7c < 0x10; local_7c = local_7c + 1) {
    if (*local_8 >= 8) {
      local_80 = *local_8 - 8;
    }
    else {
      local_80 = (uint)*local_8;
    }
    if ((*(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + local_7c) * 6) >= 0) && (*local_8 != 0x10))
    {
      if (DAT_006909e0 == local_7c) {
        local_78 = 0xb;
        local_88 = 0;
      }
      else {
        local_78 = 10;
        local_88 = 0x700;
      }
      iVar2 = (uint)local_5c[local_7c] + *(int *)(&DAT_007176c8 + (local_7c & 0xfffffffc));
      iVar3 = (uint)local_5c[local_7c + 0x10] + (local_7c & 3) * 0x45;
      iVar4 = iVar3 + 0xb6;
      FUN_00409670(local_80 * 2,iVar4,iVar2,0x3c,0x2c,DAT_006f7344,local_88);
      FUN_00407de0(iVar4,iVar2,iVar3 + 0xf2,iVar2 + 0x2c,local_78,local_78,0);
    }
    local_8 = local_8 + 1;
    if ((*local_8 >= 8) && (!bVar1)) {
      FUN_00403460(local_5c + 0x20,DAT_006f7344,0xa500,1);
      bVar1 = true;
    }
  }
  for (local_7c = 0; (int)local_7c < 0x10; local_7c = local_7c + 1) {
  iVar1 = (int)&DAT_006b2250;
    if (((-1 < *(int *)(iVar1 + (DAT_0069c99c * 0x10 + local_7c) * 6)) &&
        ((&DAT_0069f16c)[DAT_0069c99c * 0x10 + DAT_006dc7e0 * 0xe78 + local_7c] != '\x10')) &&
       ((int)*(char *)((int)&DAT_0069ced4 + DAT_0069c99c) < (int)local_7c)) {
      FUN_004091c0(2,(uint)local_5c[local_7c + 0x10] + (local_7c & 3) * 0x45 + 0xc5,
                   (uint)local_5c[local_7c] + *(int *)(&DAT_007176c8 + (local_7c & 0xfffffffc)) + 9,
                   0x28,0x24,&DAT_006b9560);
    }
  }
  FUN_0045b1e0(0,0);
}
