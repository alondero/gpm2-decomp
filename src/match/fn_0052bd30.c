// MATCH: exact
// Oracle function at virtual address 0x0052bd30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_0061b262;
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_0066d40a;
extern char DAT_0067d9d0;
extern short DAT_0067d9d2;
extern short DAT_0067d9d4;
extern short DAT_0067d9d6;
extern char DAT_00692f9c;
extern char DAT_00692fa8;
extern char DAT_0069f621;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006e932c;
extern int DAT_00713cf0;
extern int DAT_0071760c;
extern int DAT_0071be78;
extern char DAT_0071c5c4;
extern char DAT_0071c5c8;
extern char DAT_0071c5cc;
extern char DAT_0071c5d0;
extern char DAT_0071c5d4;
extern char DAT_0071c5d8;
extern char DAT_0071c5dc;
extern char DAT_0071c5e0;
extern char DAT_0071c5e4;
extern char s_dumgame_pcx_0071c598[];
extern char s_lrgslide_edy_0071c5b4[];
extern char s_studbutt_edy_0071c5a4[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int FUN_004875c0(void);
int FUN_004a2100(code *param_1);
int FUN_004ab610(void);
int FUN_004edd10(int param_1);
int FUN_004f4b30(void);
int FUN_004f7d80(int param_1,undefined4 param_2);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050abc0(void);
undefined4 FUN_0051ef20(int param_1);
int FUN_00526e60(void);
int FUN_0052c400(void);
int FUN_0052c4f0(void);
int FUN_0052d820(void);
int sprintf();

void FUN_0052bd30(void)

{
  struct frame {
    int local_44;
    int local_40;
    int consty;
    int xpos;
    undefined4 local_34 [9];
    char local_10 [12];
  } f;
  
  f.local_34[0] = 7;
  f.local_34[1] = 0x19;
  f.local_34[2] = 0x1b;
  f.local_34[3] = 0x31;
  f.local_34[4] = 0x2d;
  f.local_34[5] = 0x1d;
  f.local_34[6] = 0x2b;
  f.local_34[7] = 0x2f;
  f.local_34[8] = 0;
  FUN_00526e60();
  DAT_0071be78 = 0;
  for (f.local_44 = 0; f.local_44 < 3; f.local_44 = f.local_44 + 1) {
    DAT_006dc7e0 = DAT_00638cf0;
    *(short *)(&DAT_0067d9d0 + f.local_44 * 2) =
         (short)(char)(&DAT_0069f621)[DAT_006dc7e0 * 0xe78 + f.local_44];
  }
  if (DAT_0067d9d2 == -1) {
    DAT_0067d9d2 = DAT_0067d9d4;
    DAT_0067d9d4 = -1;
  }
  FUN_004f4b30();
  if (FUN_004112e0() != 0) {
    FUN_004a2100((void *)FUN_00407550);
    FUN_00411d80(s_dumgame_pcx_0071c598,0x104);
  }
  FUN_004edd10(0);
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_studbutt_edy_0071c5a4,DAT_006dc704,0x2940);
  FUN_00403340(s_lrgslide_edy_0071c5b4,DAT_00713cf0 + 25000,300);
  DAT_0061b262 = 7;
  FUN_0044e0e0((void *)FUN_0052c400,(void *)FUN_0052d820,(void *)FUN_00407550);
  FUN_0044e240(1,&DAT_0071c5c4,0x23a,0x199,2,0x400d,0,1,0);
  FUN_0044e240(2,&DAT_0071c5c8,500,0x199,2,0x400d,0,3,0);
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    FUN_00450010(DAT_0071760c + -1);
  }
  f.consty = 0x177;
  for (f.local_44 = 0; f.local_44 < 2; f.local_44 = f.local_44 + 1) {
    if (f.local_44 == 0) {
      f.xpos = 0xf6;
    }
    else {
      f.xpos = 0x1b9;
    }
    f.xpos = f.xpos + 0x1e;
    FUN_0044e240(f.local_44 + 10,&DAT_0071c5cc,f.xpos,f.consty,1,0,0,1,0x11);
    f.xpos = f.xpos + 0x1e;
    FUN_0044e240(f.local_44 + 0xc,&DAT_0071c5d0,f.xpos,f.consty,1,0,0,3,0x11);
    f.xpos = f.xpos + 0x1e;
    FUN_0044e240(f.local_44 + 0xe,&DAT_0071c5d4,f.xpos,f.consty,1,f.local_44 + 0x31,0,0x1f,0x11);
    f.xpos = f.xpos + 0x1e;
    FUN_0044e240(f.local_44 + 0x10,&DAT_0071c5d8,f.xpos,f.consty,1,f.local_44 + 0x31,0,0x21,0x11);
    f.xpos = f.xpos + 0x1e;
    FUN_0044e240(f.local_44 + 0x12,&DAT_0071c5dc,f.xpos,f.consty,1,f.local_44 + 0x31,0,0x23,0x11);
  }
  f.consty = 0x164;
  for (f.local_44 = 0; f.local_44 < 2; f.local_44 = f.local_44 + 1) {
    if (*(short *)(&DAT_0067d9d0 + f.local_44 * 2) != -1) {
      if (f.local_44 == 0) {
        f.xpos = 0x11e;
      }
      else {
        f.xpos = 0x1e2;
      }
      for (f.local_40 = 0; f.local_40 < 4; f.local_40 = f.local_40 + 1) {
        sprintf(f.local_10,&DAT_0071c5e0,
                (uint)*(byte *)(*(short *)(&DAT_0067d9d0 + f.local_44 * 2) * 0x606 + f.local_40 + 0x5e +
                               DAT_00638ba8));
        FUN_0046f600(f.xpos,f.consty,f.xpos + 0x19,f.consty + 0x10,f.consty,2,f.local_10,0x580);
        *(int *)(&DAT_00692f9c + (DAT_0071760c + -1) * 0x40) = f.local_44 * 5 + f.local_40 + 0x28;
        if ((FUN_0051ef20((int)*(short *)(&DAT_0067d9d0 + f.local_44 * 2)) == 0) ||
           (*(byte *)(*(short *)(&DAT_0067d9d0 + f.local_44 * 2) * 0x606 + f.local_40 + 0x5e +
                     DAT_00638ba8) == 0xff)) {
          FUN_00450010(DAT_0071760c + -1);
        }
        f.xpos = f.xpos + 0x27;
      }
      if (f.local_44 == 0) {
        f.xpos = 0x11e;
      }
      else {
        f.xpos = 0x1e2;
      }
      for (f.local_40 = 0; f.local_40 < 4; f.local_40 = f.local_40 + 1) {
        FUN_0044e800(f.local_44 * 5 + f.local_40 + 0x32,f.xpos,f.consty,0x14,0x10);
        *(int *)(&DAT_00692fa8 + (DAT_0071760c + -1) * 0x40) = f.xpos + 0x14;
        if ((FUN_0051ef20((int)*(short *)(&DAT_0067d9d0 + f.local_44 * 2)) == 0) ||
           (*(byte *)(*(short *)(&DAT_0067d9d0 + f.local_44 * 2) * 0x606 + f.local_40 + 0x5e +
                     DAT_00638ba8) != 0xff)) {
          FUN_00450010(DAT_0071760c + -1);
        }
        f.xpos = f.xpos + 0x27;
      }
    }
  }
  f.consty = 0x19c;
  f.xpos = 0xd5;
  f.local_34[7] = FUN_0052c4f0();
  for (f.local_44 = 0; f.local_44 < 8; f.local_44 = f.local_44 + 1) {
    f.xpos = f.xpos + 0x1e;
    FUN_0044e240(f.local_44 + 0x1e,&DAT_0071c5e4,f.xpos,f.consty,1,0,0,f.local_34[f.local_44],0x11);
  }
  if (DAT_0057b2ee == 0) {
    FUN_004ab610();
    _asm test eax, eax
    _asm jne LAB_0052c2f7
  }
  FUN_00450010(FUN_0044ff50(0x1e));
LAB_0052c2f7:
  f.consty = 0x146;
  for (f.local_44 = 0; f.local_44 < 2; f.local_44 = f.local_44 + 1) {
    if (*(short *)(&DAT_0067d9d0 + f.local_44 * 2) != -1) {
      _asm cmp dword ptr [ebp - 0x40], 1
      _asm sbb eax, eax
      _asm and eax, 0xffffff3a
      _asm add eax, 0x1c2
      _asm dec eax
      _asm mov dword ptr [ebp - 0x34], eax
      FUN_0044e980(f.local_44 + 0x3c,f.xpos,f.consty,0x32,0x1e);
      FUN_0044e980(f.local_44 + 0x3e,f.xpos + 0x3c,f.consty,0x32,0x1e);
      FUN_0044e980(f.local_44 + 0x40,f.xpos + 0x78,f.consty,0x32,0x1e);
    }
  }
  FUN_0044e800(5,0x115,0x25,0x140,200);
  DAT_0066d40a = 0;
  DAT_0067d9d6 = 1;
  FUN_0044ead0(0);
  FUN_004f7d80(0,DAT_006e932c);
  FUN_00509e50(0x7f00);
  FUN_0050abc0();
  FUN_004875c0();
}
