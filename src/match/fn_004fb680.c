// MATCH: partial (masked 91.3%, 33 differ)
// Oracle function at virtual address 0x004fb680. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069f6f6;
extern char DAT_0069f702;
extern char DAT_0069f708;
extern char DAT_0069f70a;
extern char DAT_0069f70c;
extern char DAT_0069f710;
extern char DAT_0069f720;
extern char DAT_0069f966;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern char s__d___2d___3d_0071b618[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0();
int FUN_00407d40();
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00414540(undefined4 param_1);
int FUN_004654a0(void);
int sprintf();
int strcpy();

void FUN_004fb680(void)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
    char *slot4;
    char *slot5;
    char *slot6;
    char *slot7;
    char *slot8;
  } s;
  int iVar1;
  short *psVar2;
  undefined4 uVar3;
  int local_fc;
  ushort *local_f0;
  uint local_ec;
  char local_dc [200];
  int local_14;
  int local_10;
  undefined4 local_c;
  int col1;
  int col2;
  int col3;
  undefined4 local_8;
  
  local_14 = 0x6e;
  local_8 = 0x32;
  local_c = 0x4b;
  col1 = 0xb9;
  col2 = 0xff;
  col3 = 0x145;
  FUN_0040bd30(0x5b);
  FUN_004654a0();
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x2321,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  iVar1 = FUN_004039a0(s.slot0,local_8,0x32,4);
  LoadStringA(DAT_006f7348,0x272c,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_004039a0(s.slot1,iVar1 + 10,0x32,6);
  DAT_006dd4f8 = 0xdc;
  local_14 = local_14 + 0x14;
  LoadStringA(DAT_006f7348,0x272d,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,local_8,local_14,0);
  LoadStringA(DAT_006f7348,0x272e,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_004039a0(s.slot3,local_c,local_14,0);
  LoadStringA(DAT_006f7348,0x272f,&DAT_006dace0,0xff);
  s.slot4 = &DAT_006dace0;
  FUN_004039a0(s.slot4,col1,local_14,0);
  LoadStringA(DAT_006f7348,0x2730,&DAT_006dace0,0xff);
  s.slot5 = &DAT_006dace0;
  FUN_004039a0(s.slot5,col2,local_14,0);
  LoadStringA(DAT_006f7348,0x2731,&DAT_006dace0,0xff);
  s.slot6 = &DAT_006dace0;
  FUN_004039a0(s.slot6,col3,local_14,0);
  local_14 = local_14 + 0x14;
  DAT_006dd4f8 = 0xb;
  for (local_fc = 0; local_fc < *(short *)(&DAT_0069f966 + DAT_006dc7e0 * 0xe78);
      local_fc = local_fc + 1) {
    iVar1 = local_fc * 0x34 + DAT_006dc7e0 * 0xe78;
    psVar2 = (short *)(&DAT_0069f6f6 + iVar1);
    FUN_004037b0(local_fc + 1,local_8,local_14,0);
    uVar3 = FUN_004087b0((int)*psVar2,local_c,local_14,0);
    FUN_004039a0(uVar3);
    FUN_004039a0(iVar1 + 0x69f6f8,0xb9,local_14,0);
    if ((*(ushort *)(&DAT_0069f720 + iVar1) == 0) || (*(short *)(&DAT_0069f708 + iVar1) == 9999)) {
      LoadStringA(DAT_006f7348,0x272b,&DAT_006dace0,0xff);
      s.slot7 = &DAT_006dace0;
      strcpy(local_dc,s.slot7);
      FUN_004039a0(local_dc,0x145,local_14,0);
      local_14 = local_14 + 0x10;
    }
    else {
      sprintf(local_dc,s__d___2d___3d_0071b618,(int)*(short *)(&DAT_0069f708 + iVar1),
              (int)*(short *)(&DAT_0069f70a + iVar1),(int)*(short *)(&DAT_0069f70c + iVar1));
      FUN_004039a0(local_dc,0xff,local_14,0);
      local_f0 = (ushort *)(&DAT_0069f710 + iVar1);
      if (*(short *)(&DAT_0069f966 + DAT_006dc7e0 * 0xe78) + -1 == local_fc) {
        local_ec = (uint)(byte)(&DAT_0069f702)[iVar1];
        FUN_00414540((int)*psVar2);
        FUN_004091c0(0,0x21f,0x20,0x40,0x40,DAT_00713cf0);
        DAT_006dd4f8 = 0xb;
        uVar3 = FUN_004087b0((int)*psVar2,0,0x2d,0);
        iVar1 = FUN_00407d40(uVar3);
        uVar3 = FUN_004087b0((int)*psVar2,0x212 - iVar1);
        FUN_004039a0(uVar3);
      }
      else {
        local_ec = 1;
      }
      for (local_10 = 0; local_10 < ((int)local_ec + 0); local_10 = local_10 + 1) {
        LoadStringA(DAT_006f7348,(uint)*local_f0,&DAT_006dace0,0xff);
        s.slot8 = &DAT_006dace0;
        sprintf(local_dc,s.slot8,(&PTR_s_Electrical_System_0071d330)[(short)local_f0[1]]);
        FUN_004039a0(local_dc,0x145,local_14,0);
        local_f0 = local_f0 + 2;
        local_14 = local_14 + 0x10;
      }
    }
    local_14 = local_14 + 2;
  }
}
