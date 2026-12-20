// MATCH: exact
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

extern char DAT_0069eb30;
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
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int local_fc;
    int iVar1;
    short *psVar2;
    ushort *local_f0;
    uint local_ec;
    int col3;
    int col2;
    int col1;
    char local_dc [200];
    int local_14;
    int local_10;
    undefined4 local_c;
    undefined4 local_8;
  } fr;
  

  fr.local_14 = 0x6e;
  fr.local_8 = 0x32;
  fr.local_c = 0x4b;
  fr.col1 = 0xb9;
  fr.col2 = 0xff;
  fr.col3 = 0x145;
  FUN_0040bd30(0x5b);
  FUN_004654a0();
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x2321,&DAT_006dace0,0xff);
  fr.slot0 = &DAT_006dace0;
  fr.iVar1 = FUN_004039a0(fr.slot0,fr.local_8,0x32,4) + 10;
  LoadStringA(DAT_006f7348,0x272c,&DAT_006dace0,0xff);
  fr.slot1 = &DAT_006dace0;
  FUN_004039a0(fr.slot1,fr.iVar1,0x32,6);
  DAT_006dd4f8 = 0xdc;
  fr.local_14 = fr.local_14 + 0x14;
  LoadStringA(DAT_006f7348,0x272d,&DAT_006dace0,0xff);
  fr.slot2 = &DAT_006dace0;
  FUN_004039a0(fr.slot2,fr.local_8,fr.local_14,0);
  LoadStringA(DAT_006f7348,0x272e,&DAT_006dace0,0xff);
  fr.slot3 = &DAT_006dace0;
  FUN_004039a0(fr.slot3,fr.local_c,fr.local_14,0);
  LoadStringA(DAT_006f7348,0x272f,&DAT_006dace0,0xff);
  fr.slot4 = &DAT_006dace0;
  FUN_004039a0(fr.slot4,fr.col1,fr.local_14,0);
  LoadStringA(DAT_006f7348,0x2730,&DAT_006dace0,0xff);
  fr.slot5 = &DAT_006dace0;
  FUN_004039a0(fr.slot5,fr.col2,fr.local_14,0);
  LoadStringA(DAT_006f7348,0x2731,&DAT_006dace0,0xff);
  fr.slot6 = &DAT_006dace0;
  FUN_004039a0(fr.slot6,fr.col3,fr.local_14,0);
  fr.local_14 = fr.local_14 + 0x14;
  DAT_006dd4f8 = 0xb;
  for (fr.local_fc = 0; fr.local_fc < *(short *)(&DAT_0069f966 + DAT_006dc7e0 * 0xe78);
      fr.local_fc = fr.local_fc + 1) {
    fr.psVar2 = (short *)(&DAT_0069eb30 + (DAT_006dc7e0 * 1) * 0xe78 + fr.local_fc * 0x34 + 0xbc6);
    FUN_004037b0(fr.local_fc + 1,fr.local_8,fr.local_14,0);
    FUN_004039a0(FUN_004087b0((int)*fr.psVar2),fr.local_c,fr.local_14,0);
    FUN_004039a0((char *)fr.psVar2 + 2,fr.col1,fr.local_14,0);
    if ((*(ushort *)((char *)fr.psVar2 + 0x2a) == 0) || (*(short *)((char *)fr.psVar2 + 0x12) == 9999)) {
      LoadStringA(DAT_006f7348,0x272b,&DAT_006dace0,0xff);
      fr.slot7 = &DAT_006dace0;
      strcpy(fr.local_dc,fr.slot7);
      FUN_004039a0(fr.local_dc,fr.col3,fr.local_14,0);
      fr.local_14 = fr.local_14 + 0x10;
    }
    else {
      sprintf(fr.local_dc,s__d___2d___3d_0071b618,(int)*(short *)((char *)fr.psVar2 + 0x12),
              (int)*(short *)((char *)fr.psVar2 + 0x14),(int)*(short *)((char *)fr.psVar2 + 0x16));
      FUN_004039a0(fr.local_dc,fr.col2,fr.local_14,0);
      fr.local_f0 = (ushort *)((char *)fr.psVar2 + 0x1a);
      if (*(short *)(&DAT_0069f966 + DAT_006dc7e0 * 0xe78) + -1 == fr.local_fc) {
        fr.local_ec = (uint)*(byte *)((char *)fr.psVar2 + 0xc);
        FUN_00414540((int)*fr.psVar2);
        FUN_004091c0(0,0x21f,0x20,0x40,0x40,DAT_00713cf0);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(FUN_004087b0((int)*fr.psVar2),0x212 - FUN_00407d40(FUN_004087b0((int)*fr.psVar2),0),0x2d,0);
      }
      else {
        fr.local_ec = 1;
      }
      for (fr.local_10 = 0; fr.local_10 < ((int)fr.local_ec + 0); fr.local_10 = fr.local_10 + 1) {
        LoadStringA(DAT_006f7348,(uint)*fr.local_f0,&DAT_006dace0,0xff);
        fr.slot8 = &DAT_006dace0;
        sprintf(fr.local_dc,fr.slot8,(&PTR_s_Electrical_System_0071d330)[(short)fr.local_f0[1]]);
        FUN_004039a0(fr.local_dc,fr.col3,fr.local_14,0);
        fr.local_f0 = fr.local_f0 + 2;
        fr.local_14 = fr.local_14 + 0x10;
      }
    }
    fr.local_14 = fr.local_14 + 2;
  }
}
