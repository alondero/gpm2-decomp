// MATCH: exact
// Oracle function at virtual address 0x004df870. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern int DAT_0069cf08;
extern unsigned char DAT_0069f2a4;
extern char DAT_006b4794;
extern char DAT_006b47f4;
extern char DAT_006b4884;
extern char DAT_006b4914;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern char DAT_006f7390;
extern char DAT_00715f80;
extern short DAT_00716120;
extern char DAT_0071a910;
extern char DAT_0071a914;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern char s__s__s_0071a908[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00411bf0(byte *param_1);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
byte * FUN_004c9950(int param_1,int param_2);
undefined4 FUN_004e4810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();
int strcpy();

void FUN_004df870(void)

{
  
  struct frame {
    char *slot21;
    char *slot20;
    char *slot19;
    char *slot18;
    char *slot17;
    char *slot16;
    char *slot15;
    char *slot14;
    char *slot13;
    char *slot12;
    char *slot11;
    char *slot10;
    char *slot9;
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int local_e8;
    char local_e4[92];
    UINT local_88;
    int local_84;
    int local_80;
    int local_7c;
    uint local_78;
    undefined4 local_74;
    char local_70[92];
    uint local_14;
    undefined4 local_10;
    undefined4 local_c;
    undefined4 local_8;
  } f;

  f.local_e8 = 0;
  f.local_74 = 0x43;
  f.local_8 = 0x5a;
  f.local_c = 0x118;
  f.local_10 = 0x19a;
  if (DAT_0069c994 == 3) {
    FUN_0040bd30(0x6a);
  }
  else {
    FUN_0040bd30(0x30);
  }
  DAT_006dd4f8 = 0xb;
  if (DAT_0069c994 == 3) {
    LoadStringA(DAT_006f7348,(uint)DAT_0069f2a4,&DAT_006e8a00,0xff);
    f.slot0 = &DAT_006e8a00;
    strcpy(f.local_e4,f.slot0);
    FUN_00411bf0(f.local_e4);
    LoadStringA(DAT_006f7348,0x3b82,&DAT_006dace0,0xff);
    f.slot1 = &DAT_006dace0;
    sprintf(f.local_70,s__s__s_0071a908,f.slot1,f.local_e4);
  }
  else {
    LoadStringA(DAT_006f7348,0x104a,&DAT_006dace0,0xff);
    f.slot2 = &DAT_006dace0;
    sprintf(f.local_70,f.slot2,(int)DAT_00716120);
  }
  LoadStringA(DAT_006f7348,0x3b3a,&DAT_006dace0,0xff);
  f.slot3 = &DAT_006dace0;
  FUN_004e4810(f.slot3,f.local_70,0x2d,0x38);
  if (DAT_0069c994 != 3) {
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x104b,&DAT_006dace0,0xff);
    f.slot4 = &DAT_006dace0;
    FUN_004039a0(f.slot4,f.local_8,0x4f,0);
    LoadStringA(DAT_006f7348,0x104c,&DAT_006dace0,0xff);
    f.slot5 = &DAT_006dace0;
    FUN_004039a0(f.slot5,f.local_c,0x4f,0);
  }
  if (DAT_0069c994 == 0) {
    f.local_84 = 0x5f;
    for (f.local_e8 = 0; f.local_e8 <= 7; f.local_e8 = f.local_e8 + 1) {
      if (((f.local_e8 != 0x10) && (f.local_e8 != 0x12)) && (f.local_e8 != 10)) {
        f.local_80 = 1 << (f.local_e8 + 9);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0((&PTR_s_Electrical_System_0071d330)[f.local_e8],f.local_8,f.local_84,0);
        if ((*(char *)((int)&DAT_0069ced4 + f.local_e8) == '\0') &&
           ((f.local_e8 == 0x11 || (f.local_e8 == 0xf)))) {
          LoadStringA(DAT_006f7348,0x104d,&DAT_006dace0,0xff);
          f.slot6 = &DAT_006dace0;
          FUN_004039a0(f.slot6,f.local_c,f.local_84,0);
        }
        else if ((byte)(&DAT_00715f80)[f.local_e8] - 1 ==
                 (int)*(char *)((int)&DAT_0069ced4 + f.local_e8)) {
          LoadStringA(DAT_006f7348,0x104e,&DAT_006dace0,0xff);
          f.slot7 = &DAT_006dace0;
          FUN_004039a0(f.slot7,f.local_c,f.local_84,0);
        }
        else {
          sprintf(f.local_70,&DAT_0071a910,
                  FUN_0045b630(0,0,f.local_e8,(int)*(char *)((int)&DAT_0069ced4 + f.local_e8),&f.local_88));
          FUN_004039a0(f.local_70,f.local_c,f.local_84,0);
        }
        DAT_006dd4f8 = 0xdc;
        _asm mov eax, dword ptr DAT_0069cf08
        _asm test dword ptr [ebp - 0x7c], eax
        _asm je feature_mask0_done
        LoadStringA(DAT_006f7348,0x104f,&DAT_006dace0,0xff);
        f.slot8 = &DAT_006dace0;
        FUN_004039a0(f.slot8,f.local_10,f.local_84,0);
feature_mask0_done:
        FUN_0045b630((int)DAT_006dc7e0,0,f.local_e8,0,&f.local_7c);
        if ((byte)(&DAT_00715f80)[f.local_e8] - 1 == f.local_7c) {
          f.local_7c = FUN_004c9950((int)DAT_006dc7e0,f.local_e8);
        }
        if (*(char *)((int)&DAT_0069ced4 + f.local_e8) < f.local_7c) {
          FUN_004091c0(2,f.local_74,f.local_84 + -2,0x14,0x14,&DAT_006f7390);
        }
        else {
          FUN_004091c0(3,f.local_74,f.local_84 + -2,0x14,0x14,&DAT_006f7390);
        }
        f.local_84 = f.local_84 + 0x10;
      }
    }
  }
  else if (DAT_0069c994 == 2) {
    LoadStringA(DAT_006f7348,0x1050,&DAT_006dace0,0xff);
    f.slot9 = &DAT_006dace0;
    FUN_004039a0(f.slot9,f.local_8,0x5f,0);
    LoadStringA(DAT_006f7348,0x1051,&DAT_006dace0,0xff);
    f.slot10 = &DAT_006dace0;
    sprintf(f.local_70,f.slot10,(int)DAT_0069ced0 / 10,(int)DAT_0069ced0 % 10,
            (int)DAT_0069ced2 / 10,(int)DAT_0069ced2 % 10);
    FUN_004039a0(f.local_70,f.local_c,0x5f,0);
    LoadStringA(DAT_006f7348,0x1052,&DAT_006dace0,0xff);
    f.slot11 = &DAT_006dace0;
    FUN_004039a0(f.slot11,f.local_8,0x6e,0);
    LoadStringA(DAT_006f7348,0x1053,&DAT_006dace0,0xff);
    f.slot12 = &DAT_006dace0;
    sprintf(f.local_70,f.slot12,(int)DAT_0069cefa);
    FUN_004039a0(f.local_70,f.local_c,0x6e,0);
    DAT_006dd4f8 = 0xdc;
    if ((DAT_0069cf08 & 0x10000000) != 0) {
      LoadStringA(DAT_006f7348,0x104f,&DAT_006dace0,0xff);
      f.slot13 = &DAT_006dace0;
      FUN_004039a0(f.slot13,f.local_10,0x6f,0);
    }
    if ((DAT_0069cf08 & 0x20000000) != 0) {
      LoadStringA(DAT_006f7348,0x104f,&DAT_006dace0,0xff);
      f.slot14 = &DAT_006dace0;
      FUN_004039a0(f.slot14,f.local_10,0x5f,0);
    }
    if (((*(short *)(&DAT_006b47f4 + DAT_006dc7e0 * 0x1b0) < DAT_0069cefa) ||
        (*(short *)(&DAT_006b4884 + DAT_006dc7e0 * 0x1b0) < DAT_0069cefa)) ||
       (*(short *)(&DAT_006b4914 + DAT_006dc7e0 * 0x1b0) < DAT_0069cefa)) {
      FUN_004091c0(2,f.local_74,0x6d,0x14,0x14,&DAT_006f7390);
    }
    else {
      FUN_004091c0(3,f.local_74,0x6d,0x14,0x14,&DAT_006f7390);
    }
    FUN_004091c0(3,f.local_74,0x5d,0x14,0x14,&DAT_006f7390);
    f.local_84 = 0x7f;
    for (f.local_e8 = 0; f.local_e8 < 9; f.local_e8 = f.local_e8 + 1) {
      DAT_006dd4f8 = 0xb;
      _asm xor eax, eax
      _asm mov ax, word ptr DAT_0069cefc
      _asm mov edx, 1
      _asm mov cl, byte ptr [ebp - 0xe4]
      _asm shl edx, cl
      _asm and eax, edx
      _asm mov dword ptr [ebp - 0x10], eax
      f.local_78 = (uint)((DAT_0069cf08 & 1 << f.local_e8) != 0);
      FUN_004039a0((&PTR_s_Active_Suspension_0071e6f8)[f.local_e8],f.local_8,f.local_84,0);
      if (f.local_14 != 0) {
        LoadStringA(DAT_006f7348,0x1054,&DAT_006dace0,0xff);
        f.slot15 = &DAT_006dace0;
        FUN_004039a0(f.slot15,f.local_c,f.local_84,0);
      }
      else {
        LoadStringA(DAT_006f7348,0x1055,&DAT_006dace0,0xff);
        f.slot16 = &DAT_006dace0;
        FUN_004039a0(f.slot16,f.local_c,f.local_84,0);
      }
      DAT_006dd4f8 = 0xdc;
      if (f.local_78 != 0) {
        LoadStringA(DAT_006f7348,0x104f,&DAT_006dace0,0xff);
        f.slot17 = &DAT_006dace0;
        FUN_004039a0(f.slot17,f.local_10,f.local_84,0);
      }
      if (((1 << f.local_e8 & (uint)*(ushort *)(&DAT_006b4794 + DAT_006dc7e0 * 0x1b0))
           != 0) && (f.local_14 != 0)) {
        FUN_004091c0(2,f.local_74,f.local_84 + -2,0x14,0x14,&DAT_006f7390);
      }
      else {
        FUN_004091c0(3,f.local_74,f.local_84 + -2,0x14,0x14,&DAT_006f7390);
      }
      f.local_84 = f.local_84 + 0x10;
    }
  }
  else if (DAT_0069c994 == 1) {
    f.local_84 = 0x5f;
    for (f.local_e8 = 0xb; f.local_e8 < 0x13; f.local_e8 = f.local_e8 + 1) {
      if ((f.local_e8 != 0x12) && (f.local_e8 != 0x10)) {
        f.local_80 = 1 << (f.local_e8 + 9);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0((&PTR_s_Electrical_System_0071d330)[f.local_e8],f.local_8,f.local_84,0);
        if ((*(char *)((int)&DAT_0069ced4 + f.local_e8) == '\0') &&
           ((f.local_e8 == 0x11 || (f.local_e8 == 0xf)))) {
          LoadStringA(DAT_006f7348,0x1054,&DAT_006dace0,0xff);
          f.slot18 = &DAT_006dace0;
          FUN_004039a0(f.slot18,f.local_c,f.local_84,0);
        }
        else if ((byte)(&DAT_00715f80)[f.local_e8] - 1 ==
                 (int)*(char *)((int)&DAT_0069ced4 + f.local_e8)) {
          LoadStringA(DAT_006f7348,0x1056,&DAT_006dace0,0xff);
          f.slot19 = &DAT_006dace0;
          FUN_004039a0(f.slot19,f.local_c,f.local_84,0);
        }
        else {
          sprintf(f.local_70,&DAT_0071a914,
                  FUN_0045b630(0,0,f.local_e8,(int)*(char *)((int)&DAT_0069ced4 + f.local_e8),&f.local_88));
          FUN_00411bf0(f.local_70);
          FUN_004039a0(f.local_70,f.local_c,f.local_84,0);
        }
        DAT_006dd4f8 = 0xdc;
        _asm mov eax, dword ptr DAT_0069cf08
        _asm test dword ptr [ebp - 0x7c], eax
        _asm je feature_mask1_done
        LoadStringA(DAT_006f7348,0x104f,&DAT_006dace0,0xff);
        f.slot20 = &DAT_006dace0;
        FUN_004039a0(f.slot20,f.local_10,f.local_84,0);
feature_mask1_done:
        FUN_0045b630((int)DAT_006dc7e0,0,f.local_e8,0,&f.local_7c);
        if ((byte)(&DAT_00715f80)[f.local_e8] - 1 == f.local_7c) {
          f.local_7c = FUN_004c9950((int)DAT_006dc7e0,f.local_e8);
        }
        if (*(char *)((int)&DAT_0069ced4 + f.local_e8) < f.local_7c) {
          FUN_004091c0(2,f.local_74,f.local_84 + -2,0x14,0x14,&DAT_006f7390);
        }
        else {
          FUN_004091c0(3,f.local_74,f.local_84 + -2,0x14,0x14,&DAT_006f7390);
        }
        f.local_84 = f.local_84 + 0x10;
      }
    }
  }
  else if (DAT_0069c994 == 3) {
    f.local_84 = 0x5f;
    f.local_88 = (DAT_0069f2a4 - 1) * 7 + 7;
    DAT_006dd4f8 = 0xdc;
    for (f.local_e8 = 0; f.local_e8 < 7; f.local_e8 = f.local_e8 + 1) {
      LoadStringA(DAT_006f7348,f.local_88,&DAT_006dace0,0xff);
      f.slot21 = &DAT_006dace0;
      FUN_004039a0(f.slot21,0x3c,f.local_84,0);
      f.local_88 = f.local_88 + 1;
      f.local_84 = f.local_84 + 0x10;
    }
  }
}
