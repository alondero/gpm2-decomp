// MATCH: partial (masked 86.8%, 58 differ)
// Oracle function at virtual address 0x00459110. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7378;
extern unsigned char DAT_0071505c;
extern char DAT_00717958;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int FUN_004039a0();
int FUN_00407d40();
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00454370(uint param_1);
int FUN_00459650(unsigned int param_1,int param_2);
int FUN_0045a1d0(unsigned int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004654a0(void);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int sprintf();
int strcpy();

void FUN_00459110(void)

{
  int iVar1;

  struct {
    int iVar1;
    int iVar2;
    undefined1 local_8c;
    int local_88;
    int local_84;
    int local_80;
  } s;
  int local_78 [11];
  uint local_4c;
  undefined1 local_4[2];
  char local_44 [12];
  int local_38 [10];
  int local_10;
  int local_c;
  undefined4 local_8;
  
  s.local_88 = 0;
  local_8 = 0;
  local_38[0] = 0x87;
  local_38[1] = 300;
  local_38[2] = 0x1d1;
  local_38[3] = 0x87;
  local_38[4] = 300;
  local_38[5] = 0x1d1;
  local_38[6] = 0x87;
  local_38[7] = 300;
  local_38[8] = 0x1d1;
  local_78[0] = 0x78;
  local_78[1] = 0x78;
  local_78[2] = 0x78;
  local_78[3] = 0xd7;
  local_78[4] = 0xd7;
  local_78[5] = 0xd7;
  local_78[6] = 0x136;
  local_78[7] = 0x136;
  local_78[8] = 0x136;
  local_78[9] = 0;
  local_4[0] = 0;
  local_4[1] = 0;
  FUN_0040bd30(10);
  FUN_004654a0();
  DAT_006dd4f8 = -0x20;
  FUN_0045a1d0(DAT_0069c994,DAT_0069c998,0xf,0x31,0);
  s.local_80 = 5;
  for (; s.local_88 < 9; s.local_88 = s.local_88 + 1) {
    DAT_006dd4f8 = '\v';
    s.iVar1 = local_38[s.local_88];
    local_c = s.iVar1 + 0x1e;
    s.iVar2 = FUN_00407d40((&PTR_s_Active_Suspension_0071e6f8)[s.local_88],0,local_78[s.local_88] + -0x12,
                         0);
    FUN_004039a0((&PTR_s_Active_Suspension_0071e6f8)[s.local_88],(s.iVar1 + 0x1e) - (s.iVar2 >> 1));
    if (((DAT_006dc7e0 == DAT_0069c994) || (DAT_0071505c != '\0')) || (DAT_00645d02 == 6)) {
      s.local_84 = (uint)(byte)(&DAT_0069f050)[DAT_0069c994 * 0xe78 + s.local_88];
      LoadStringA(DAT_006f7348,0x23a4,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
      sprintf(local_44,iVar1,s.local_84 / 10);
    }
    else {
      strcpy(local_44,&DAT_00717958);
      s.local_84 = 100;
      s.iVar1 = local_78[s.local_88];
      local_78[10] = (int)(byte)(&DAT_0069f050)[DAT_0069c994 * 0xe78 + s.local_88];
      local_4c = (uint)(byte)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + s.local_88];
      if (local_4c == local_78[10]) {
        local_4[0] = 0x3d;
      }
      else if (local_4c < (uint)local_78[10]) {
        local_4[0] = 0x2b;
      }
      else if ((uint)local_78[10] < local_4c) {
        local_4[0] = 0x2d;
      }
      local_38[9] = FUN_00407d40(&local_4[0],local_8);
      local_10 = (int)DAT_006dd4f8;
      DAT_006dd4f8 = 10;
      FUN_004039a0(&local_4[0],(local_c - (local_38[9] + 2)) + -0x27,s.iVar1 + 0x2f,local_8);
      FUN_004039a0(&local_4[0],local_c + 0x2b,s.iVar1 + 0x2f,local_8);
      DAT_006dd4f8 = 0xe0;
      FUN_004039a0(&local_4[0],(local_c + -0x28) - (local_38[9] + 2),s.iVar1 + 0x2e,local_8);
      FUN_004039a0(&local_4[0],local_c + 0x2a,s.iVar1 + 0x2e,local_8);
      DAT_006dd4f8 = (char)local_10;
    }
    FUN_00476150(local_c + -0x24,local_78[s.local_88] + 0x2f,0x46,0xc,s.local_84,100,4);
    s.iVar1 = local_c;
    FUN_004039a0(local_44,s.iVar1 - (FUN_00407d40(local_44,0,local_78[s.local_88] + 0x2e) >> 1),0);
    FUN_00459650(s.local_88,0);
    if (DAT_00645d02 == 6) {
      if ((byte)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + s.local_88] <
          (byte)(&DAT_0069f050)[DAT_0069c994 * 0xe78 + s.local_88]) {
        s.local_8c = 0;
      }
      else if ((byte)(&DAT_0069f050)[DAT_0069c994 * 0xe78 + s.local_88] <
               (char)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + s.local_88]) {
        s.local_8c = 1;
      }
      else {
        s.local_8c = 2;
      }
      FUN_004091c0(s.local_8c,*(int *)(&DAT_00692f74 + s.local_80 * 0x40) + 0x46,
                   *(int *)(&DAT_00692f78 + s.local_80 * 0x40) + 0x2d,0x10,0x10,DAT_006f7378 + 0x9060)
      ;
      s.local_80 = s.local_80 + 1;
    }
  }
  if (DAT_00645d02 != 6) {
    DAT_006dd4f8 = -0x24;
    LoadStringA(DAT_006f7348,0x1a21,&DAT_006dace0,0xff);
    FUN_004039a0(&DAT_006dace0,0xf5,0x184,0);
  }
  if (DAT_00645d02 != 6) {
    FUN_00454370(0);
  }
}
