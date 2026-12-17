// MATCH: exact
// Oracle function at virtual address 0x004972e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef rand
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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00638810;
extern char DAT_00638812;
extern char DAT_00638814;
extern char DAT_00638816;
extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645fc6;
extern char DAT_0064666f;
extern short DAT_0064745c;
extern char DAT_00647460;
extern char DAT_00651250;
extern char DAT_00651252;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern char DAT_00662c80;
extern short DAT_0066d128;
extern short DAT_0066d12a;
extern short DAT_0066d12c;
extern char DAT_0066d110;
extern char DAT_0066d12e;
extern short DAT_0066d16e;
extern short DAT_0066d170;
extern short DAT_0066d172;
extern char DAT_0066d174;
extern unsigned char DAT_0066d188;
extern short DAT_0066d24e;
extern short DAT_0066d3b4;
extern char DAT_0066d3e0;
extern char DAT_0066d3e2;
extern char DAT_0066d3e4;
extern char DAT_0066d3e6;
extern char DAT_0066d3e8;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern char DAT_0066dea0;
extern char DAT_0066dea4;
extern char DAT_0066dea8;
extern unsigned short DAT_0066e508;
extern int DAT_0066e50c;
extern char DAT_0066e540;
extern short DAT_0067d82c;
extern short DAT_0067d9d6;
extern char DAT_0069cbb0;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern char DAT_0069ec0d;
extern unsigned char DAT_0069ec11;
extern char DAT_0069f2a8;
extern short DAT_006ac454;
extern short DAT_006ac458;
extern short DAT_006ac45a;
extern short DAT_006ac45c;
extern char DAT_006ac440;
extern char DAT_006ac45e;
extern short DAT_006ac49e;
extern short DAT_006ac4a0;
extern short DAT_006ac4a2;
extern char DAT_006ac4a4;
extern unsigned char DAT_006ac4b8;
extern char DAT_006adb20;
extern char DAT_006adb2d;
extern char DAT_006adb2f;
extern char DAT_006adb34;
extern char DAT_006b1ca0;
extern char DAT_006b65f0;
extern char DAT_006b6608;
extern char DAT_006b660a;
extern char DAT_006b660c;
extern char DAT_006b664e;
extern char DAT_006b6650;
extern char DAT_006b6652;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short DAT_00718778;
extern short _DAT_0064604c;
undefined * FUN_004087b0(int param_1);
int FUN_0046ed50(int param_1,int param_2);
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_00487130();
int FUN_004952d0(int param_1);
int FUN_0049a8f0(int param_1,int param_2);
int FUN_0049bba0(int param_1);
int FUN_004a0a20(int param_1);
int FUN_004a1850(void);
int FUN_004a18f0(int param_1);
char FUN_004aba40(int param_1);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
undefined4 FUN_004c3230(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004fc400(int param_1);
void FUN_0050ca80(int param_1,int param_2,int param_3);
int FUN_005126f0(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
int FUN_0051f7e0(int param_1,undefined1 param_2);
int FUN_00522da0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
int FUN_00527180(int param_1);
int FUN_0052e550(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0052e690(undefined4 param_1,int param_2,int param_3);
int FUN_00531b00(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00531b70(undefined1 param_1,undefined4 param_2,undefined4 param_3,char *param_4, char *param_5,undefined1 param_6);
int FUN_00532960(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int rand();
int sprintf();
int strcpy();


char FUN_004972e0(int param_1)

{
  struct frame {
    char *slot9;
    char *slot10;
    char *slot8;
    char *slot7;
    char *slot5;
    char *slot6;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    char local_148 [100];
    char local_e4 [100];
    int local_80;
    int local_7c;
    int local_78;
    int local_74;
    undefined *local_70;
    undefined *local_6c;
    char local_68 [100];
  } f;
  
  f.local_6c = &DAT_0066e540 +
             param_1 * 0x438 + (uint)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) * 0xc;
  f.local_70 = &DAT_00662c80 +
             param_1 * 0x438 + (uint)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) * 0xc;
  if (((*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8) < 1) &&
      (0 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
     (*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8) < 0x1e)) {
    return 0;
  }
  (*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))++;
    (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))++;
    (*(short *)(param_1 * 0x606 + 0x1c + DAT_00638ba8))--;
    if (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) == 1) {
      FUN_0046ed50((int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8),
                   *(byte *)(param_1 * 0x606 + 0x26 + DAT_00638ba8));
    }
    FUN_0049bba0(param_1);
    FUN_004952d0(param_1);
    FUN_004a18f0(param_1,1);
    if ((DAT_0066dc37 == '\x05') &&
       ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')) {
      f.local_74 = (rand() * 10) / 0x7fff;
      if (f.local_74 == 0) {
        if (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 0x10) {
          FUN_004b4010(0x33,0,3,(int)(char)(&DAT_006adb20)
                                           [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae
                                           ],(int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8),0
                       ,0);
        }
      }
      else if (f.local_74 == 1) {
        if (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 0x10) {
          if (((int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) | 0) <
              *(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8)) {
            FUN_004b4010(0x33,0,9,(int)(char)(&DAT_006adb20)
                                             [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                                              0xae],
                         (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8),0,0);
          }
          if (*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) <
              ((int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) | 0)) {
            FUN_004b4010(0x33,0,10,
                         (int)(char)(&DAT_006adb20)
                                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                         (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8),0,0);
          }
        }
      }
      else if (((f.local_74 == 2) && (0x19 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
              (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 3)) {
        FUN_004b4010(0x33,0,0x13,
                     (&DAT_0069eb30)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],0,0,
                     0);
      }
      else if (f.local_74 == 3) {
        f.local_78 = (uint)DAT_006ac4b8 - (*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
        if ((1 < f.local_78) && (f.local_78 < 0x14)) {
          FUN_004b4010(0x33,0,0x16,
                       (int)(char)(&DAT_006adb20)
                                  [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],0,0,
                       f.local_78);
        }
      }
      else if (f.local_74 == 4) {
        if ((0x28 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) &&
           (1 < *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8))) {
          FUN_004b4010(0x33,0,0x29,
                       (int)(char)(&DAT_006adb20)
                                  [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],0,0,0);
        }
      }
      else if ((((f.local_74 == 5) && (9 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
               (*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 0xf)) &&
              (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 6)) {
        FUN_004b4010(0x3e,0,4,(int)(char)(&DAT_006adb20)
                                         [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                     0,0,0);
      }
    }
    else if ((DAT_0066dc37 == '\x05') && ((rand() * 100) / 0x7fff == 0)) {
      if ((rand() * 3) / 0x7fff == 0) {
        FUN_004b4010(0x33,0,0x28,
                     (int)(char)(&DAT_006adb20)
                                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                     (&DAT_0069eb30)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],0,0)
        ;
      }
      else {
        FUN_004b4010(0x33,0,0x1e,
                     (int)(char)(&DAT_006adb20)
                                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                     (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8),0,0);
      }
    }
    if ((short)DAT_00645fc6 < (short)(ushort)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
      DAT_00645fc6 = (ushort)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8);
      if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && (DAT_0066dc37 == '\x05')) {
        FUN_00532960(1,0,0x65,DAT_00645fc6,0);
        FUN_00482840(1,1);
      }
      if (DAT_0066dc37 == '\x05') {
        f.local_74 = FUN_004a0a20(*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) + 1);
        f.local_78 = FUN_004a0a20(*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) + 2);
        if (((FUN_004aba40(param_1) == '\0') && (FUN_004aba40(f.local_78) == '\0')) &&
           (FUN_004aba40(f.local_74) == '\0')) {
          if (*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 1) {
            FUN_004b4010(0x41,0,1,(int)(char)(&DAT_006adb20)
                                             [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                                              0xae],0,0,0);
          }
          else {
            if (((rand() * 2) / 0x7fff == 0) &&
               (2 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) {
              if ((rand() * 2) / 0x7fff == 0) {
                FUN_004b4010(0x33,0,0xb,
                             (int)(char)(&DAT_006adb20)
                                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                             (int)(char)(&DAT_006adb20)
                                        [*(short *)(f.local_74 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                             (int)(char)(&DAT_006adb20)
                                        [*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                             *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
              }
              else {
                if ((rand() * 2) / 0x7fff == 0) {
                  FUN_004b4010(0x33,0,0x20,
                               (&DAT_0069eb30)
                               [*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                               (int)DAT_00718778,0,
                               *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
                }
                else if (*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 0x28) {
                  FUN_004b4010(0x33,0,0x25,0,0,0,
                               (int)*(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8) -
                               (uint)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8));
                }
              }
            }
            else {
              if (((rand() * 2) / 0x7fff == 0) &&
                 (2 < *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))) {
                FUN_004b4010(0x33,0,5,(&DAT_0069eb30)
                                      [*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                             (&DAT_0069eb30)
                             [*(short *)(f.local_74 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                             (&DAT_0069eb30)
                             [*(short *)(f.local_78 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                             *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
              }
              else if (1 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
                FUN_004b4010(0x33,0,0x10,
                             (int)(char)(&DAT_006adb20)
                                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                             (int)DAT_006ac454,*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1,
                             0);
              }
            }
          }
        }
      }
      if ((DAT_00645fc6 == 3) && (DAT_0066dc37 == '\x05')) {
        for (f.local_78 = 0; f.local_78 < 0x27; f.local_78 = f.local_78 + 1) {
          if (*(byte *)(f.local_78 * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
            continue;
          }
          if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
            continue;
          }
          if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
            continue;
          }
          if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8d) {
            continue;
          }
          if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x85) {
            continue;
          }
          if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x13) {
            continue;
          }
          if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8e) {
            continue;
          }
f.local_74 = (char)(&DAT_006adb34)
                 [*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] * 0x14 +
           0xb;
if ((rand() * f.local_74) / 0x7fff == 0) {
  *(undefined2 *)(f.local_78 * 0x606 + 0x78 + DAT_00638ba8) = 3;
  FUN_0052e690(9,f.local_78,0xffffffff);
  LoadStringA(DAT_006f7348,0x2309,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  sprintf(f.local_68,f.slot0,
          FUN_004087b0((int)*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8)));
  if (DAT_0057b2ee != 0) {
    LoadStringA(DAT_006f7348,0x2308,&DAT_006dace0,0xff);
    f.slot1 = &DAT_006dace0;
    FUN_00531b70(1,0xfb,DAT_006e932c,f.local_68,f.slot1,0);
  }
  else {
    if (DAT_0066d40a != 0) {
      LoadStringA(DAT_006f7348,0x2308,&DAT_006dace0,0xff);
      f.slot2 = &DAT_006dace0;
      FUN_00531b00(DAT_006e932c,f.local_68,f.slot2,0);
    }
  }
  FUN_004b4010(0x3f,0,1,(int)(char)(&DAT_006adb20)
                                   [*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8) *
                                    0xae],0,0,0);
}
        }
      }
    }
    *(undefined2 *)(&DAT_00638810 + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
    *(undefined2 *)(&DAT_00638812 + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x24 + DAT_00638ba8);
    *(ushort *)(&DAT_00638814 + param_1 * 0xe) =
         (ushort)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8);
    *(undefined2 *)(&DAT_00638816 + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x4e2 + DAT_00638ba8);
    *(undefined2 *)(&DAT_00638818 + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
    *(undefined2 *)(&DAT_0063881a + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
    *(undefined2 *)(&DAT_0063881c + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
    *(undefined2 *)(&DAT_00651250 + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
    *(undefined2 *)(&DAT_00651252 + param_1 * 0xe) =
         *(undefined2 *)(param_1 * 0x606 + 0x24 + DAT_00638ba8);
    *(ushort *)(&DAT_00651254 + param_1 * 0xe) =
         (ushort)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8);
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) &&
       ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')) {
      FUN_00532960(0,param_1,0x6b,0,0);
    }
    if (1 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 3
      _asm sub eax, ecx
      _asm movsx eax, word ptr DAT_0065125c[eax*2]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 9
      _asm add ecx, edx
      _asm add ecx, edx
      _asm lea ecx, [ecx + ecx*2]
      _asm mov edx, dword ptr DAT_00638ba8
      _asm movsx ecx, word ptr [ecx + edx + 0x4e8]
      _asm add eax, ecx
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 3
      _asm sub ecx, edx
      _asm mov word ptr DAT_0065125c[ecx*2], ax
      while (*(short *)(&DAT_0065125c + param_1 * 0xe) >= 1000) {
        *(short *)(&DAT_0065125c + param_1 * 0xe) -= 1000;
        (*(short *)(&DAT_0065125a + param_1 * 0xe))++;
      }
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 3
      _asm sub eax, ecx
      _asm movsx eax, word ptr DAT_0065125a[eax*2]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 9
      _asm add ecx, edx
      _asm add ecx, edx
      _asm lea ecx, [ecx + ecx*2]
      _asm mov edx, dword ptr DAT_00638ba8
      _asm movsx ecx, word ptr [ecx + edx + 0x4e6]
      _asm add eax, ecx
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 3
      _asm sub ecx, edx
      _asm mov word ptr DAT_0065125a[ecx*2], ax
      while (*(short *)(&DAT_0065125a + param_1 * 0xe) >= 0x3c) {
        *(short *)(&DAT_0065125a + param_1 * 0xe) -= 0x3c;
        (*(short *)(&DAT_00651258 + param_1 * 0xe))++;
      }
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 3
      _asm sub eax, ecx
      _asm movsx eax, word ptr DAT_00651258[eax*2]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 9
      _asm add ecx, edx
      _asm add ecx, edx
      _asm lea ecx, [ecx + ecx*2]
      _asm mov edx, dword ptr DAT_00638ba8
      _asm movsx ecx, word ptr [ecx + edx + 0x4e4]
      _asm add eax, ecx
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 3
      _asm sub ecx, edx
      _asm mov word ptr DAT_00651258[ecx*2], ax
      while (*(short *)(&DAT_00651258 + param_1 * 0xe) >= 0x3c) {
        *(short *)(&DAT_00651258 + param_1 * 0xe) -= 0x3c;
        (*(short *)(&DAT_00651256 + param_1 * 0xe))++;
      }
      *(undefined2 *)(param_1 * 0x606 + 0x4ea + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00651256 + param_1 * 0xe);
      *(undefined2 *)(param_1 * 0x606 + 0x4ec + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00651258 + param_1 * 0xe);
      *(undefined2 *)(param_1 * 0x606 + 0x4ee + DAT_00638ba8) =
           *(undefined2 *)(&DAT_0065125a + param_1 * 0xe);
      *(undefined2 *)(param_1 * 0x606 + 0x4f0 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_0065125c + param_1 * 0xe);
      (&DAT_0064666f)[param_1 * 0x5a + (uint)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)] =
           *(undefined1 *)(param_1 * 0x606 + 0xc + DAT_00638ba8);
    }
    FUN_0049a8f0(param_1,0);
    *(undefined2 *)(f.local_70 + 2) = *(undefined2 *)(param_1 * 0x606 + 0x4ea + DAT_00638ba8);
    *(undefined2 *)(f.local_70 + 4) = *(undefined2 *)(param_1 * 0x606 + 0x4ec + DAT_00638ba8);
    *(undefined2 *)(f.local_70 + 6) = *(undefined2 *)(param_1 * 0x606 + 0x4ee + DAT_00638ba8);
    *(undefined2 *)(f.local_70 + 8) = *(undefined2 *)(param_1 * 0x606 + 0x4f0 + DAT_00638ba8);
    *(undefined2 *)(f.local_6c + 4) = *(undefined2 *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
    *(undefined2 *)(f.local_6c + 6) = *(undefined2 *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
    *(undefined2 *)(f.local_6c + 8) = *(undefined2 *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
    _asm mov eax, dword ptr [ebp + 8]
    _asm mov ecx, eax
    _asm shl eax, 9
    _asm add eax, ecx
    _asm add eax, ecx
    _asm lea eax, [eax + eax*2]
    _asm mov ecx, dword ptr DAT_00638ba8
    _asm movsx eax, word ptr [eax + ecx + 0x1a]
    _asm test eax, eax
    _asm jle lap_valid_zero
    _asm mov eax, dword ptr [ebp + 8]
    _asm mov ecx, eax
    _asm shl eax, 9
    _asm add eax, ecx
    _asm add eax, ecx
    _asm lea eax, [eax + eax*2]
    _asm mov ecx, dword ptr DAT_00638ba8
    _asm mov al, byte ptr [eax + ecx + 0x21]
    _asm and eax, 0xff
    _asm cmp eax, 1
    _asm jg lap_valid_one
lap_valid_zero:
    f.local_6c[0xb] = 0;
    goto lap_valid_done;
lap_valid_one:
    f.local_6c[0xb] = 1;
lap_valid_done:
    if ((((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') &&
        (3 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
       (0x2f < *(byte *)(param_1 * 0x606 + 0x50d + DAT_00638ba8))) {
      FUN_005126f0(param_1,FUN_00527180(param_1),0x70,0);
    }
    if ((((DAT_0066dc37 == '\x05') && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1)) ||
        ((DAT_0066dc37 != '\x05' && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1)))) &&
       (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) != 0x84)) {
      if ((DAT_0066d40a == 0) && (DAT_0067d9d6 == 0)) {
        *(undefined2 *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x8d;
        if ((DAT_0066e508 & 8) != 0) {
          for (f.local_7c = 0; f.local_7c < (int)(uint)(byte)(&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78];
              f.local_7c = f.local_7c + 1) {
            *(undefined1 *)
             ((uint)*(byte *)(param_1 * 0x606 + 0x511 + DAT_00638ba8) * 3 + param_1 * 0x606 + 0x519
             + DAT_00638ba8) = 100;
            *(undefined1 *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) = 10;
            *(undefined1 *)(param_1 * 0x606 + 0x5a1 + DAT_00638ba8) = 100;
            FUN_0049bba0(param_1);
          }
        }
        else {
          FUN_0049bba0(param_1);
          FUN_0049bba0(param_1);
        }
        FUN_0050ca80(param_1,FUN_00487130(),0);
      }
      if ((FUN_004c3230(0,(int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
                           (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
                           (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8),0,
                           (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                           (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                           (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8)) == 1) &&
          (0 < *(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8))) {
        *(undefined2 *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8) =
             *(undefined2 *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
        *(undefined2 *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8) =
             *(undefined2 *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
        *(undefined2 *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8) =
             *(undefined2 *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
        *(char *)(param_1 * 0x606 + 0x505 + DAT_00638ba8) =
             (char)((uint)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
        if ((DAT_0066d40a == 0) && (DAT_0067d9d6 == 0)) {
          _asm mov eax, dword ptr [ebp + 8]
          _asm mov ecx, eax
          _asm shl eax, 9
          _asm add eax, ecx
          _asm add eax, ecx
          _asm lea eax, [eax + eax*2]
          _asm mov ecx, dword ptr DAT_00638ba8
          _asm xor ebx, ebx
          _asm mov bl, byte ptr [eax + ecx + 0x505]
          _asm call rand
          _asm add eax, eax
          _asm mov ecx, 0x7fff
          _asm cdq
          _asm idiv ecx
          _asm add ebx, eax
          _asm mov eax, dword ptr [ebp + 8]
          _asm mov ecx, eax
          _asm shl eax, 9
          _asm add eax, ecx
          _asm add eax, ecx
          _asm lea eax, [eax + eax*2]
          _asm mov ecx, dword ptr DAT_00638ba8
          _asm mov byte ptr [eax + ecx + 0x505], bl
        }
        if ((DAT_0066e508 & 8) != 0) {
          for (f.local_80 = 0; f.local_80 < 4; f.local_80 = f.local_80 + 1) {
            if ((uint)(byte)(&DAT_0066d3e0)[f.local_80 * 10] ==
                (int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)) {
              break;
            }
          }
          if (FUN_004c3230(0,(int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8),0,
                               *(undefined2 *)(&DAT_0066d3e4 + f.local_80 * 10),
                               *(undefined2 *)(&DAT_0066d3e6 + f.local_80 * 10),
                               *(undefined2 *)(&DAT_0066d3e8 + f.local_80 * 10)) == 1) {
            (&DAT_0066d3e2)[f.local_80 * 10] = *(undefined1 *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
            *(undefined2 *)(&DAT_0066d3e4 + f.local_80 * 10) =
                 *(undefined2 *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
            *(undefined2 *)(&DAT_0066d3e6 + f.local_80 * 10) =
                 *(undefined2 *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
            *(undefined2 *)(&DAT_0066d3e8 + f.local_80 * 10) =
                 *(undefined2 *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
          }
        }
        *(undefined1 *)(param_1 * 0x606 + 0x504 + DAT_00638ba8) = 1;
        *(ushort *)(param_1 * 0x606 + 0x74 + DAT_00638ba8) =
             (ushort)((int)*(short *)(param_1 * 0x606 + 0x74 + DAT_00638ba8) | 0x20);
        FUN_005126f0(param_1,param_1,0x6f,0);
        if (((rand() * 0x17) / 0x7fff == 0) && (7 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))
           ) {
          FUN_004b4010(0x33,0,0x24,
                       (int)(char)(&DAT_006adb20)
                                  [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],0,0,0);
        }
        if (DAT_0066dc37 == '\x02') {
          if (3 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
            FUN_004b4010(0x49,0,3,(int)(char)(&DAT_006adb20)
                                             [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                                              0xae],0,0,0);
          }
          else {
            if ((rand() * 3) / 0x7fff == 0) {
              FUN_004b4010(0x49,0,2,(int)(char)(&DAT_006adb20)
                                               [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                                                0xae],0,0,0);
            }
          }
          FUN_00522da0(&DAT_006b1ca0,param_1,0,
                       (int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
                       (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
                       (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8),0);
          FUN_004f5770(FUN_004f58c0(5));
          FUN_004f5770(FUN_004f58c0(6));
        }
      }
      if ((((DAT_0066dc37 == '\x05') && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1)) &&
          (0 < *(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8))) &&
         (FUN_004c3230(0,(int)*(short *)(&DAT_00638818 + param_1 * 0xe),
                               (int)*(short *)(&DAT_0063881a + param_1 * 0xe),
                               (int)*(short *)(&DAT_0063881c + param_1 * 0xe),0,(int)DAT_0066d128,
                               (int)DAT_0066d12a,(int)DAT_0066d12c) != 0)) {
        if (DAT_0067d9d6 != 0) {
          FUN_004b4010(0x33,0,1,(int)(char)(&DAT_006adb20)
                                           [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae
                                           ],(int)DAT_006ac454,0,0);
        }
        else {
          FUN_004b4010(0x33,1,1,(int)(char)(&DAT_006adb20)
                                           [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae
                                           ],(int)DAT_006ac454,0,0);
        }
        FUN_0052e690(8,param_1,0xffffffff);
        if (DAT_0066d128 == 9999) {
          LoadStringA(DAT_006f7348,0x3b98,&DAT_006dace0,0xff);
          f.slot3 = &DAT_006dace0;
          sprintf(f.local_e4,f.slot3,FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                               (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
        }
        else {
          LoadStringA(DAT_006f7348,0x23ac,&DAT_006dace0,0xff);
          f.slot4 = &DAT_006dace0;
          sprintf(f.local_e4,f.slot4,FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                               (int)DAT_0066d128,(int)DAT_0066d12a,(int)DAT_0066d12c,
                               (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
        }
        if (DAT_0057b2ee != 0) {
          LoadStringA(DAT_006f7348,0x23ad,&DAT_006dace0,0xff);
          f.slot6 = &DAT_006dace0;
          FUN_00531b70(1,0xfb,DAT_006e932c,f.local_e4,f.slot6,0);
        }
        else {
          if (DAT_0066d40a != 0) {
            LoadStringA(DAT_006f7348,0x23ad,&DAT_006dace0,0xff);
            f.slot5 = &DAT_006dace0;
            FUN_00531b00(DAT_006e932c,f.local_e4,f.slot5,0);
          }
        }
        DAT_006ac458 = *(undefined2 *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
        DAT_006ac45a = *(undefined2 *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
        DAT_006ac45c = *(undefined2 *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
                strcpy(&DAT_006ac440 + 0x1e,(char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
        DAT_0066d128 = *(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
        DAT_0066d12a = *(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
        DAT_0066d12c = *(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
                strcpy(&DAT_0066d110 + 0x1e,(char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
        *(undefined2 *)(&DAT_006b6608 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
             *(undefined2 *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
        *(undefined2 *)(&DAT_006b660a + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
             *(undefined2 *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
        *(undefined2 *)(&DAT_006b660c + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
             *(undefined2 *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
                strcpy(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94 + 0x1e,(char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
      }
      else if (((DAT_0066dc37 == '\x02') &&
               (((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1 && (DAT_0066d40a != 0)) ||
                ((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1 && (DAT_0066d40a == 0))))))
              && (FUN_004c3230(0,(int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                                       (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                                       (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8),0,
                                       (int)DAT_0066d16e,(int)DAT_0066d170,(int)DAT_0066d172) != 0)) {
        FUN_0052e690(0x11,param_1,0xffffffff);
        if (DAT_0066d16e == 9999) {
          LoadStringA(DAT_006f7348,0x3b97,&DAT_006dace0,0xff);
          f.slot7 = &DAT_006dace0;
          sprintf(f.local_148,f.slot7,FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                               (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
        }
        else {
          LoadStringA(DAT_006f7348,0x3b03,&DAT_006dace0,0xff);
          f.slot8 = &DAT_006dace0;
          sprintf(f.local_148,f.slot8,FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                               (int)DAT_0066d16e,(int)DAT_0066d170,(int)DAT_0066d172,
                               (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                               (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
        }
        _DAT_0064604c = 1;
        if (DAT_0057b2ee != 0) {
          LoadStringA(DAT_006f7348,0x23ad,&DAT_006dace0,0xff);
          f.slot10 = &DAT_006dace0;
          FUN_00531b70(1,0xfb,DAT_006e932c,f.local_148,f.slot10,0);
        }
        else {
          if (DAT_0066d40a != 0) {
            FUN_004b4010(0x49,0,0xb,
                         (int)(char)(&DAT_006adb20)
                                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],0,0,0
                        );
            LoadStringA(DAT_006f7348,0x23ad,&DAT_006dace0,0xff);
            f.slot9 = &DAT_006dace0;
            FUN_00531b00(DAT_006e932c,f.local_148,f.slot9,0);
          }
        }
        DAT_006ac49e = *(undefined2 *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
        DAT_006ac4a0 = *(undefined2 *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
        DAT_006ac4a2 = *(undefined2 *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
                strcpy(&DAT_006ac440 + 0x64,(char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
        DAT_0066d16e = *(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
        DAT_0066d170 = *(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
        DAT_0066d172 = *(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
                strcpy(&DAT_0066d110 + 0x64,(char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
        *(undefined2 *)(&DAT_006b664e + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
             *(undefined2 *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
        *(undefined2 *)(&DAT_006b6650 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
             *(undefined2 *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
        *(undefined2 *)(&DAT_006b6652 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
             *(undefined2 *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
                strcpy(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94 + 0x64,(char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
      }
    }
    _asm xor eax, eax
    _asm mov al, byte ptr DAT_0066dc37
    _asm cmp eax, 5
    _asm jne lap_reset_needed
    _asm mov eax, dword ptr [ebp + 8]
    _asm mov ecx, eax
    _asm shl eax, 9
    _asm add eax, ecx
    _asm add eax, ecx
    _asm lea eax, [eax + eax*2]
    _asm mov ecx, dword ptr DAT_00638ba8
    _asm mov al, byte ptr [eax + ecx + 0x21]
    _asm and eax, 0xff
    _asm cmp eax, 1
    _asm jne lap_reset_needed
    _asm jmp lap_reset_done
lap_reset_needed:
    *(undefined2 *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8) = 0;
    *(undefined2 *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8) = 0;
    *(undefined2 *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8) = 0;
    *(undefined2 *)(param_1 * 0x606 + 0x4e2 + DAT_00638ba8) = 0;
lap_reset_done:
    if ((((DAT_0066e508 & 7) != 3) && (DAT_00645d00 == param_1)) &&
       (((DAT_0066e508 & 7) == 1 || ((DAT_0066e508 & 7) == 2)))) {
      FUN_004a1850();
    }
    if (((DAT_0066dc37 == '\x02') &&
        (*(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8) <=
         (short)(ushort)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) ||
       ((DAT_0066dc37 != '\x02' &&
        (*(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8) <
         (short)(ushort)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))))) {
      if (DAT_0066dc37 != '\x02') {
        (*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))--;
      }
      if ((DAT_0066dc37 != '\x05') && (DAT_0066dc37 != '\x04')) {
        *(undefined2 *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8) = 2;
      }
      else {
        if (DAT_0066dc37 == '\x05') {
          *(undefined2 *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x87;
          DAT_0066d24e++;
          FUN_00522da0(&DAT_0069cbb0,param_1,(int)*(short *)(param_1 * 0x606 + 0x4ea + DAT_00638ba8)
                       ,(int)*(short *)(param_1 * 0x606 + 0x4ec + DAT_00638ba8),
                       (int)*(short *)(param_1 * 0x606 + 0x4ee + DAT_00638ba8),
                       (int)*(short *)(param_1 * 0x606 + 0x4f0 + DAT_00638ba8),
                       *(undefined1 *)(param_1 * 0x606 + 0x21 + DAT_00638ba8));
          _asm movsx eax, word ptr DAT_0064745c
          _asm cmp eax, -1
          _asm je finished_race_body
          _asm jmp finished_race_done
finished_race_body:
            DAT_0064745c = (short)param_1;
            *(undefined4 *)(&DAT_0066dea0 + DAT_0066e50c * 0x10) = 9;
            *(int *)(&DAT_0066dea4 + DAT_0066e50c * 0x10) = param_1;
            *(undefined4 *)(&DAT_0066dea8 + DAT_0066e50c * 0x10) = 0xffffffff;
            DAT_0066e50c = DAT_0066e50c + 1;
            FUN_0052e550(6,param_1,0);
            for (f.local_78 = 0; f.local_78 < 0x27; f.local_78 = f.local_78 + 1) {
              if (*(byte *)(f.local_78 * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
                continue;
              }
              if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
                continue;
              }
              if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
                continue;
              }
              if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8d) {
                continue;
              }
              if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x13) {
                continue;
              }
              if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8e) {
                continue;
              }
              *(undefined2 *)(f.local_78 * 0x606 + 8 + DAT_00638ba8) =
                   *(undefined2 *)(f.local_78 * 0x606 + 6 + DAT_00638ba8);
              *(undefined2 *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) = 0x87;
              (&DAT_00647460)[f.local_78] = 0;
            }
finished_race_done:
          ;
        }
      }
      if (DAT_00645d00 == param_1) {
        FUN_00482840(4,1);
      }
      return 1;
    }
    if (DAT_00645d00 == param_1) {
        FUN_00482840(4,1);
      }
      if (((((int)DAT_0066d188 >> 1) + 0xf <
            (int)(uint)*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) &&
          (((&DAT_0069ec11)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] & 0x10) == 0)
          ) && ((int)(uint)*(byte *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) <
                4 - (char)(&DAT_006adb2f)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae])
         ) {
        *(char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) =
             '\x04' - (&DAT_006adb2f)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
      }
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 9
      _asm add eax, ecx
      _asm add eax, ecx
      _asm lea eax, [eax + eax*2]
      _asm mov ecx, dword ptr DAT_00638ba8
      _asm xor ebx, ebx
      _asm mov bl, byte ptr [eax + ecx + 0x50d]
      _asm call rand
      _asm shl eax, 2
      _asm lea eax, [eax + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm mov ecx, 0x7fff
      _asm cdq
      _asm idiv ecx
      _asm cmp ebx, eax
      _asm jle wear_random_done
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 9
      _asm add eax, ecx
      _asm add eax, ecx
      _asm lea eax, [eax + eax*2]
      _asm mov ecx, dword ptr DAT_00638ba8
      _asm mov al, byte ptr [eax + ecx + 0x50d]
      _asm and eax, 0xff
      _asm cmp eax, 0x64
      _asm jge wear_random_done
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 9
      _asm add eax, ecx
      _asm add eax, ecx
      _asm lea eax, [eax + eax*2]
      _asm mov ecx, dword ptr DAT_00638ba8
      _asm movsx eax, word ptr [eax + ecx + 0x22]
      _asm mov ecx, eax
      _asm shl eax, 3
      _asm sub eax, ecx
      _asm lea eax, [eax + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm sub eax, ecx
      _asm movsx ebx, byte ptr DAT_006adb2d[eax]
      _asm call rand
      _asm lea eax, [eax + eax*2]
      _asm add eax, eax
      _asm mov ecx, 0x7fff
      _asm cdq
      _asm idiv ecx
      _asm cmp ebx, eax
      _asm jg wear_random_done
        *(undefined1 *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) = 100;
        *(short *)(param_1 * 0x606 + 0x50e + DAT_00638ba8) =
             (rand() * (DAT_0066d3b4 + -4)) / 0x7fff + 2;
wear_random_done:
      ;
      if (((DAT_0066dc37 == '\x05') && (3 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
         ((((*(byte *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) < 100 &&
            ((7 < *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) && (0xe < DAT_0067d82c)))) &&
           (5 < (byte)(&DAT_0069f2a8)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]))
          && ((rand() * 0x3d) / 0x7fff == 0)))) {
        FUN_0051f7e0(param_1,(rand() * 5) / 0x7fff + 5);
      }
      FUN_004a1850();
      if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) &&
         ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')) {
        FUN_00532960(1,param_1,0x69,0,0);
      }
      if ((((*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
           (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
          (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x86)) &&
         ((*(char *)((uint)*(byte *)(param_1 * 0x606 + 0x511 + DAT_00638ba8) * 3 + param_1 * 0x606 +
                     0x519 + DAT_00638ba8) == '\0' ||
          (*(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) == '\0')))) {
        *(undefined1 *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) = 0;
      }
      _asm xor eax, eax
      _asm mov ax, word ptr DAT_0066e508
      _asm test al, 8
      _asm je race_terminal_zero
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm shl eax, 9
      _asm add eax, ecx
      _asm add eax, ecx
      _asm lea eax, [eax + eax*2]
      _asm mov ecx, dword ptr DAT_00638ba8
      _asm movsx eax, word ptr [eax + ecx + 0x1a]
      _asm cmp eax, 1
      _asm jl race_terminal_zero
      FUN_004fc400(1);
      _asm mov al, 1
      _asm jmp race_terminal_done
race_terminal_zero:
      _asm xor al, al
      _asm jmp race_terminal_done
race_terminal_done:
      ;
}
