// MATCH: partial (masked 86.1%, 98 differ)
// Oracle function at virtual address 0x0051ae30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071c260;
extern unsigned char DAT_0071c264;
extern char s___2d__0071c240[];
extern char s_________0071c248[];
extern char s__d___2d___3d_0071c250[];
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00407d40();
undefined * FUN_004087b0(int param_1);
int sprintf();
int strcpy();

void FUN_0051ae30(void)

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
    char *slot9;
  } s;
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  unsigned int local_1bc;
  int local_18c;
  int local_184;
  int aiStack_17c [39];
  int local_e0;
  int aiStack_dc [39];
  int local_40;
  int local_3c;
  char local_38 [52];
  
  for (local_184 = 0; local_184 < 0x27; local_184 = local_184 + 1) {
    aiStack_17c[local_184] = local_184;
    if ((*(byte *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) ||
       ((uint)*(byte *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37 + 0x14)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      if ((*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) < 2) ||
         (5 < *(short *)(local_184 * 0x606 + 0x4f4 + DAT_00638ba8))) {
        aiStack_dc[local_184] = 0xffffff;
      }
      else {
        aiStack_dc[local_184] =
             *(short *)(local_184 * 0x606 + 0x4f4 + DAT_00638ba8) * 60000 +
             *(short *)(local_184 * 0x606 + 0x4f6 + DAT_00638ba8) * 1000 +
             (int)*(short *)(local_184 * 0x606 + 0x4f8 + DAT_00638ba8);
      }
    }
    else {
      aiStack_dc[local_184] = 0x7fffffff;
    }
  }
  for (local_184 = 0; local_184 < 0x26; local_184 = local_184 + 1) {
    for (local_18c = 0; local_18c < 0x26; local_18c = local_18c + 1) {
      if (aiStack_dc[local_18c + 1] < aiStack_dc[local_18c]) {
        iVar3 = aiStack_dc[local_18c + 1];
        aiStack_dc[local_18c + 1] = aiStack_dc[local_18c];
        aiStack_dc[local_18c] = iVar3;
        local_3c = aiStack_17c[local_18c + 1];
        aiStack_17c[local_18c + 1] = aiStack_17c[local_18c];
        aiStack_17c[local_18c] = local_3c;
      }
    }
  }
  DAT_006dd4f8 = 10;
  LoadStringA(DAT_006f7348,0x2339,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  FUN_00403d00(s.slot0,0x140,0x3f,9);
  DAT_006dd4f8 = 0xe0;
  LoadStringA(DAT_006f7348,0x2339,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_00403d00(s.slot1,0x140,0x3d,9);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,7,0x88,0);
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_004039a0(s.slot3,0x145,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  s.slot4 = &DAT_006dace0;
  FUN_004039a0(s.slot4,0x8e,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  s.slot5 = &DAT_006dace0;
  FUN_004039a0(s.slot5,0x1cc,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9b,&DAT_006dace0,0xff);
  s.slot6 = &DAT_006dace0;
  FUN_004039a0(s.slot6,0xe4,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9b,&DAT_006dace0,0xff);
  s.slot7 = &DAT_006dace0;
  FUN_004039a0(s.slot7,0x223,0x88,0);
  if (DAT_0066dc37 == 5) {
    LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
    s.slot8 = &DAT_006dace0;
    FUN_004039a0(s.slot8,0x125,0x88,0);
    LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
    s.slot9 = &DAT_006dace0;
    FUN_004039a0(s.slot9,0x263,0x88,0);
  }
  DAT_006dd4f8 = 0xb;
  for (local_184 = 0; local_184 < 0x1a; local_184 = local_184 + 1) {
    if (local_184 >= 0xd) {
      local_40 = 0x145;
      local_1bc = (local_184 + -0xd) * 0x10;
    }
    else {
      local_40 = 7;
      local_1bc = local_184 << 4;
    }
    local_e0 = local_1bc + 0x98;
    iVar3 = aiStack_17c[local_184];
    if (((DAT_0066e508 & 8) == 0) || ((iVar3 >= 0 && (iVar3 <= 11)))) {
      if ((*(byte *)(iVar3 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) ||
         ((uint)*(byte *)(iVar3 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37 + 0x14)) {
        bVar1 = true;
      }
      else {
        bVar1 = false;
      }
      if (bVar1) {
        DAT_006dd4f8 = 0xb;
        if ((&DAT_0069eb3b)[*(short *)(iVar3 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
          DAT_006dd4f8 = 0xdc;
        }
        sprintf(local_38,s___2d__0071c240,local_184 + 1);
        FUN_004039a0(local_38,local_40,local_e0,0);
        uVar2 = FUN_004087b0((int)*(short *)(iVar3 * 0x606 + 0x22 + DAT_00638ba8),local_40 + 0x16,
                             local_e0,0);
        FUN_004039a0(uVar2);
        FUN_004039a0(&DAT_0069e0f0 +
                     (uint)(byte)(&DAT_0069eb30)
                                 [*(short *)(iVar3 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
                     local_40 + 0x87,local_e0,0);
        if ((*(short *)(iVar3 * 0x606 + 0x4f4 + DAT_00638ba8) < 6) &&
           ((*(short *)(iVar3 * 0x606 + 0x4f4 + DAT_00638ba8) < 6 ||
            (1 < *(byte *)(iVar3 * 0x606 + 0x21 + DAT_00638ba8))))) {
          sprintf(local_38,s__d___2d___3d_0071c250,
                  (int)*(short *)(iVar3 * 0x606 + 0x4f4 + DAT_00638ba8),
                  (int)*(short *)(iVar3 * 0x606 + 0x4f6 + DAT_00638ba8),
                  (int)*(short *)(iVar3 * 0x606 + 0x4f8 + DAT_00638ba8));
        }
        else {
          sprintf(local_38,s_________0071c248);
        }
        FUN_004039a0(local_38,local_40 + 0xdf,local_e0,0);
        if ((*(short *)(iVar3 * 0x606 + 0x4f4 + DAT_00638ba8) < 6) &&
           ((*(short *)(iVar3 * 0x606 + 0x4f4 + DAT_00638ba8) < 6 ||
            (1 < *(byte *)(iVar3 * 0x606 + 0x21 + DAT_00638ba8))))) {
          sprintf(local_38,&DAT_0071c264,(uint)*(byte *)(iVar3 * 0x606 + 0x505 + DAT_00638ba8));
        }
        else {
          strcpy(local_38,&DAT_0071c260);
        }
        if (DAT_0066dc37 == 5) {
          iVar4 = local_40 + 0x12e;
          FUN_004039a0(local_38,iVar4 - FUN_00407d40(local_38,0),local_e0,0);
        }
      }
    }
  }
}
