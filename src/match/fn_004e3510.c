// MATCH: exact
// Oracle function at virtual address 0x004e3510. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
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

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb38;
extern unsigned char DAT_0069eb58;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069ef18;
extern unsigned char DAT_0069ef4c;
extern unsigned char DAT_0069ef80;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2b2;
extern unsigned char DAT_0069f2b3;
extern unsigned char DAT_0069f2b4;
extern unsigned char DAT_0069f61c;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006b6604;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071aab4;
extern unsigned char DAT_0071aab8;
extern unsigned char DAT_0071aabc;
extern unsigned char DAT_0071aac0;
extern unsigned char DAT_0071aac4;
extern unsigned char DAT_0071aac8;
extern unsigned char DAT_0071aacc;
extern unsigned char *PTR_s_Brazil_0071e800;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s__s___s_0071aaac[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
undefined * FUN_0042aef0(int param_1,int param_2);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_00450ad0(void);
char * FUN_00477ad0(char *param_1,char *param_2);
undefined4 FUN_004e4810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();
int strcat();
int strcpy();

void FUN_004e3510(void)

{
  struct frame {
    char *slot18;
    char *slot19;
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
    char *slot20;
    int iVar3;
    undefined4 uVar4;
    int loopj;
    int switchi;
    int ypos;
    byte *pbVar5;
    int bVar1;
    char local_bc[92];
    char local_60[92];
  } f;
  
  f.switchi = 0;
  FUN_0040bd30(0x39);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b3b,&DAT_006e8a00,0xff);
  f.slot20 = &DAT_006e8a00;
  LoadStringA(DAT_006f7348,0x3b3a,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  FUN_004e4810(f.slot0,f.slot20,0x2d,0x38);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x22c3,&DAT_006dace0,0xff);
  f.slot1 = &DAT_006dace0;
  FUN_004039a0(f.slot1,0xa7,0x79,0);
  LoadStringA(DAT_006f7348,0x22c4,&DAT_006dace0,0xff);
  f.slot2 = &DAT_006dace0;
  FUN_004039a0(f.slot2,0x14e,0x79,0);
  LoadStringA(DAT_006f7348,0x22c5,&DAT_006dace0,0xff);
  f.slot3 = &DAT_006dace0;
  FUN_004039a0(f.slot3,0x7e,0xf8,0);
  LoadStringA(DAT_006f7348,0x22c6,&DAT_006dace0,0xff);
  f.slot4 = &DAT_006dace0;
  FUN_004039a0(f.slot4,0x13e,0xf8,0);
  LoadStringA(DAT_006f7348,0x22c7,&DAT_006dace0,0xff);
  f.slot5 = &DAT_006dace0;
  FUN_004039a0(f.slot5,0x129,0x177,0);
  LoadStringA(DAT_006f7348,100,&DAT_006dace0,0xff);
  f.slot6 = &DAT_006dace0;
  FUN_004039a0(f.slot6,0x32,0x5a,0);
  LoadStringA(DAT_006f7348,0x65,&DAT_006dace0,0xff);
  f.slot7 = &DAT_006dace0;
  FUN_004039a0(f.slot7,0x121,0x5a,0);
  f.ypos = 0x78;
  for (f.loopj = 0; f.loopj < 5; f.loopj = f.loopj + 1) {
    f.ypos = f.ypos + 0x14;
    LoadStringA(DAT_006f7348,f.loopj + 0x66,&DAT_006dace0,0xff);
    f.slot8 = &DAT_006dace0;
    FUN_004039a0(f.slot8,0x31,f.ypos,0);
  }
  f.ypos = 0xf8;
  for (f.loopj = 0; f.loopj < 3; f.loopj = f.loopj + 1) {
    f.ypos = f.ypos + 0x14;
    LoadStringA(DAT_006f7348,f.loopj + 0x6b,&DAT_006dace0,0xff);
    f.slot9 = &DAT_006dace0;
    FUN_004039a0(f.slot9,0x31,f.ypos,0);
  }
  f.ypos = 0x146;
  for (f.loopj = 0; f.loopj < 3; f.loopj = f.loopj + 1) {
    f.ypos = f.ypos + 0x14;
    LoadStringA(DAT_006f7348,f.loopj + 0x6e,&DAT_006dace0,0xff);
    f.slot10 = &DAT_006dace0;
    FUN_004039a0(f.slot10,0x31,f.ypos,0);
  }
  LoadStringA(DAT_006f7348,0x71,&DAT_006dace0,0xff);
  f.slot11 = &DAT_006dace0;
  FUN_004039a0(f.slot11,0x129,0x158,0);
  DAT_006dd4f8 = 0xdc;
  for (f.switchi = 0; f.switchi < 0xf; f.switchi = f.switchi + 1) {
    f.bVar1 = -1;
    f.uVar4 = -1;
    f.local_60[0] = '\0';
    switch(f.switchi) {
    case 0:
      strcpy(f.local_bc,(&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[DAT_0069c994 * 0xe78]]
            );
      FUN_004039a0(f.local_bc,0x9e,0x5a,0);
      break;
    case 1:
      sprintf(f.local_bc,s__s___s_0071aaac,
              &DAT_006b65f0 + (uint)(byte)(&DAT_0069eb58)[DAT_0069c994 * 0xe78] * 0x94,
              (&PTR_s_Brazil_0071e800)
              [*(short *)(&DAT_006b6604 + (uint)(byte)(&DAT_0069eb58)[DAT_0069c994 * 0xe78] * 0x94)]
             );
      FUN_004039a0(f.local_bc,0x169,0x5a,0);
      break;
    case 2:
      f.iVar3 = FUN_00441650(DAT_0069c994);
      strcpy(f.local_bc,&DAT_006b10e0 + (char)(&DAT_006b3d30)[f.iVar3 * 0x4c] * 0x14);
            if (0 < (&DAT_006b3d3c)[f.iVar3 * 0x4c]) {
        f.iVar3 = (uint)(byte)(&DAT_0069eee4)[DAT_0069c994 * 0xe78];
        if (f.iVar3 == 0x21) {
          LoadStringA(DAT_006f7348,0x21ff,&DAT_006dace0,0xff);
          f.slot12 = &DAT_006dace0;
          strcpy(f.local_60,f.slot12);
        }
        else if (f.iVar3 == 0x20) {
          strcpy(f.local_60,&(&DAT_0069eb30)[DAT_0069c994 * 0xe78] + 0x3c6);
        }
        else {
          strcpy(f.local_60,&DAT_006b10e0 + (char)(&DAT_006b3d30)[f.iVar3 * 0x4c] * 0x14);
        }
            }
      else {
        strcpy(f.local_60,f.local_bc);
            }
      FUN_004039a0(f.local_bc,0xa5,0x8e,0);
      FUN_004039a0(f.local_60,0x14d,0x8e,0);
      break;
    case 3:
      f.iVar3 = FUN_004416b0(DAT_0069c994);
      strcpy(f.local_bc,&DAT_006aceb0 + (char)(&DAT_006ac4e0)[f.iVar3 * 0x4c] * 0x14);
            if (0 < (&DAT_006ac4ec)[f.iVar3 * 0x4c]) {
        f.iVar3 = (uint)(byte)(&DAT_0069ef18)[DAT_0069c994 * 0xe78];
        if (f.iVar3 == 0x21) {
          LoadStringA(DAT_006f7348,0x21ff,&DAT_006dace0,0xff);
          f.slot13 = &DAT_006dace0;
          strcpy(f.local_60,f.slot13);
        }
        else if (f.iVar3 == 0x20) {
          strcpy(f.local_60,&(&DAT_0069eb30)[DAT_0069c994 * 0xe78] + 0x3fa);
        }
        else {
          strcpy(f.local_60,&DAT_006aceb0 + (char)(&DAT_006ac4e0)[f.iVar3 * 0x4c] * 0x14);
        }
            }
      else {
        strcpy(f.local_60,f.local_bc);
            }
      FUN_004039a0(f.local_bc,0xa5,0xa2,0);
      FUN_004039a0(f.local_60,0x14d,0xa2,0);
      break;
    case 4:
      f.iVar3 = FUN_00441710(DAT_0069c994);
      strcpy(f.local_bc,&DAT_0069dc50 + (char)(&DAT_006b3d30)[f.iVar3 * 0x4c] * 0x14);
            if (0 < (&DAT_006ad15c)[f.iVar3 * 0x4c]) {
        f.iVar3 = (uint)(byte)(&DAT_0069ef4c)[DAT_0069c994 * 0xe78];
        if (f.iVar3 == 0x21) {
          LoadStringA(DAT_006f7348,0x21ff,&DAT_006dace0,0xff);
          f.slot14 = &DAT_006dace0;
          strcpy(f.local_60,f.slot14);
        }
        else if (f.iVar3 == 0x20) {
          strcpy(f.local_60,&(&DAT_0069eb30)[DAT_0069c994 * 0xe78] + 0x42e);
        }
        else {
          strcpy(f.local_60,&DAT_0069dc50 + (char)(&DAT_006ad150)[f.iVar3 * 0x4c] * 0x14);
        }
            }
      else {
        strcpy(f.local_60,f.local_bc);
            }
      FUN_004039a0(f.local_bc,0xa5,0xb6,0);
      FUN_004039a0(f.local_60,0x14d,0xb6,0);
      break;
    case 5:
      f.iVar3 = FUN_00441770(DAT_0069c994);
      strcpy(f.local_bc,&DAT_006b30e0 + (char)(&DAT_006b3d30)[f.iVar3 * 0x4c] * 0x14);
            if (0 < (&DAT_0069d24c)[f.iVar3 * 0x4e]) {
        f.iVar3 = (uint)(byte)(&DAT_0069ef80)[DAT_0069c994 * 0xe78];
        if (f.iVar3 == 0x21) {
          LoadStringA(DAT_006f7348,0x21ff,&DAT_006dace0,0xff);
          f.slot15 = &DAT_006dace0;
          strcpy(f.local_60,f.slot15);
        }
        else if (f.iVar3 == 0x20) {
          strcpy(f.local_60,&(&DAT_0069eb30)[DAT_0069c994 * 0xe78] + 0x462);
        }
        else {
          strcpy(f.local_60,&DAT_006b30e0 + (char)(&DAT_0069d240)[f.iVar3 * 0x4e] * 0x14);
        }
            }
      else {
        strcpy(f.local_60,f.local_bc);
            }
      FUN_004039a0(f.local_bc,0xa5,0xca,0);
      FUN_004039a0(f.local_60,0x14d,0xca,0);
      break;
    case 6:
      FUN_00477ad0(&DAT_006b60d0 +
                   (char)(&DAT_0069defd)[(uint)(byte)(&DAT_0069eb35)[DAT_0069c994 * 0xe78] * 0x20] *
                   0x14,f.local_bc);
      strcat(f.local_bc,&DAT_0071aab4);
      strcat(f.local_bc,(&PTR_s_Brazil_0071e800)
                      [*(short *)(&DAT_0069defe +
                                 (uint)(byte)(&DAT_0069eb35)[DAT_0069c994 * 0xe78] * 0x20)]);
      f.bVar1 = (&DAT_0069eb37)[DAT_0069c994 * 0xe78];
      if ((&DAT_0069eb38)[DAT_0069c994 * 0xe78] != '') {
        FUN_00477ad0(&DAT_006b60d0 + (uint)(byte)(&DAT_0069eb38)[DAT_0069c994 * 0xe78] * 0x14,
                     f.local_60);
        strcat(f.local_60,&DAT_0071aab8);
        strcat(f.local_60,(&PTR_s_Brazil_0071e800)
                        [*(short *)(&DAT_0069defe +
                                   (uint)(byte)(&DAT_0069eb38)[DAT_0069c994 * 0xe78] * 0x20)]);
      }
      else if (0 <= f.bVar1) {
        LoadStringA(DAT_006f7348,0x106a,&DAT_006dace0,0xff);
        f.slot16 = &DAT_006dace0;
        sprintf(f.local_60,f.slot16,(uint)f.bVar1);
      }
      FUN_004039a0(f.local_bc,0xa5,0xde,0);
      FUN_004039a0(f.local_60,0x14d,0xde,0);
      break;
    case 7:
    case 8:
    case 9:
      f.iVar3 = FUN_004417d0(DAT_0069c994,f.switchi + -7) + -1;
      _asm cmp f.iVar3, 0
      _asm jge case79_body
      _asm jmp switch_loop_done
case79_body:
        LoadStringA(DAT_006f7348,0x22c8,&DAT_006dace0,0xff);
        f.slot17 = &DAT_006dace0;
        sprintf(f.local_bc,f.slot17,FUN_004087b0(f.iVar3),
                (uint)(byte)(&DAT_006adb29)[f.iVar3 * 0xae]);
        FUN_004039a0(f.local_bc,0x7c,(f.switchi + -7) * 0x14 + 0x10c,0);
        f.pbVar5 = (byte *)FUN_0042aef0(DAT_0069c994,f.switchi + -7);
        if (f.pbVar5[0x30] != 0) {
          f.iVar3 = (uint)*f.pbVar5;
          if (f.iVar3 < 0x4e) {
            LoadStringA(DAT_006f7348,0x22c8,&DAT_006dace0,0xff);
            f.slot19 = &DAT_006dace0;
            sprintf(f.local_bc,f.slot19,FUN_004087b0(f.iVar3),(uint)f.pbVar5[6]);
            FUN_004039a0(f.local_bc,0x143,(f.switchi + -7) * 0x14 + 0x10c,0);
          }
        }
        else {
          LoadStringA(DAT_006f7348,0x21ff,&DAT_006dace0,0xff);
          f.slot18 = &DAT_006dace0;
          FUN_004039a0(f.slot18,0x143,(f.switchi + -7) * 0x14 + 0x10c,0);
        }
      break;
    case 10:
      sprintf(f.local_bc,&DAT_0071aabc,(uint)(byte)(&DAT_0069f2b2)[DAT_0069c994 * 0xe78]);
      FUN_004039a0(f.local_bc,0xd4,0x158,0);
      break;
    case 0xb:
      sprintf(f.local_bc,&DAT_0071aac0,(uint)(byte)(&DAT_0069f2b3)[DAT_0069c994 * 0xe78]);
      FUN_004039a0(f.local_bc,0xd4,0x16c,0);
      break;
    case 0xc:
      sprintf(f.local_bc,&DAT_0071aac4,(uint)(byte)(&DAT_0069f2b4)[DAT_0069c994 * 0xe78]);
      FUN_004039a0(f.local_bc,0xd4,0x180,0);
      break;
    case 0xd:
      sprintf(f.local_bc,&DAT_0071aac8,(uint)*(ushort *)(&DAT_0069f61c + DAT_0069c994 * 0xe78));
      FUN_004039a0(f.local_bc,0x1cc,0x158,0);
      break;
    case 0xe:
      sprintf(f.local_bc,&DAT_0071aacc,(byte)(&DAT_0069f2a6)[DAT_0069c994 * 0xe78] + 1);
      FUN_004039a0(f.local_bc,0x1cc,0x178,0);
      break;
    default:
      FUN_00450ad0();
      break;
    }
switch_loop_done:
    ;
  }
  FUN_004091c0((&DAT_0069eb33)[DAT_0069c994 * 0xe78],0x192,0x30,0x80,0x1e,DAT_006f7344);
}
