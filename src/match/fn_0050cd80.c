// MATCH: partial (masked 88.5%, 291 differ)
// Oracle function at virtual address 0x0050cd80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define qsort qsort_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef qsort
#undef rand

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

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_0064745c;
extern char DAT_00647460;
extern char DAT_00651250;
extern char DAT_00651252;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern char DAT_0066d110;
extern char DAT_0066d18d;
extern char DAT_0066d18e;
extern short DAT_0066d190;
extern char DAT_0066d192;
extern char DAT_0066d193;
extern char DAT_0066d194;
extern short DAT_0066d196;
extern unsigned char DAT_0066d200;
extern short DAT_0066d252;
extern short DAT_0066d26a;
extern short DAT_006811a0;
extern char DAT_0069cbb0;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern char DAT_0069eb3b;
extern unsigned char DAT_0069f2a8;
extern char DAT_0069f4ec;
extern char DAT_0069f62a;
extern char DAT_0069f62c;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb57;
extern char DAT_006b47ae;
extern char DAT_006b4802;
extern char DAT_006b65f0;
int FUN_0049d630();
int FUN_004a0a20(int param_1);
int FUN_0050f5f0(int param_1);
int FUN_0050ffe0(void);
int FUN_005111e0(int car);
int FUN_00511300(int param_1);
int FUN_005115b0(int param_1,int param_2,int param_3);
int FUN_00511610();
char FUN_0051f8a0(int car);
int FUN_00521730(void);
int FUN_00522da0();
int memset();
int qsort();
int rand();


void FUN_0050cd80(void)

{
  char *pcVar1;
  byte *pbVar2;
  short sVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  size_t local_28c;
  uint local_288;
  uint local_27c;
  uint local_270;
  byte local_26c [232];
  uint local_184;
  int local_180;
  uint local_17c;
  int local_178;
  int local_174;
  uint local_170;
  uint auStack_16c [39];
  uint local_d0;
  uint local_cc;
  int local_c8;
  short *local_c4;
  int local_c0;
  char local_bc;
  uint local_b8 [39];
  int local_1c;
  uint local_18;
  uint local_14;
  int local_10;
  byte local_c;
  int local_8;
  
  local_184 = 0;
  local_c = 0;
  if ((DAT_0057b2ee == 0) || (DAT_0057b2e6 == 0)) {
    local_184 = FUN_004a0a20(0);
    if ((DAT_0064745c == -1) || (*(short *)(DAT_0064745c * 0x606 + 0x4ea + DAT_00638ba8) < 2)) {
      if (((int)(*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) + 3) <
           (int)*(short *)(local_184 * 0x606 + 0x1e + DAT_00638ba8)) && (DAT_0064745c == -1)) {
        for (local_1c = 0; (local_1c < 0x27 && (*(short *)(local_1c * 0x606 + 0x502 + DAT_00638ba8) != 0)); local_1c = local_1c + 1) {
        }
        for (local_c0 = 0; (local_c0 < 0x27 && (*(short *)(local_c0 * 0x606 + 0x502 + DAT_00638ba8) != 8)); local_c0 = local_c0 + 1) {
        }
        for (local_184 = 0; (int)local_184 < (int)(short)DAT_0066d26a; local_184 = local_184 + 1) {
          FUN_0049d630(local_184);
          local_26c[local_184 * 6] = (byte)local_184;
          *(int *)(local_26c + local_184 * 6 + -4) =
               (int)*(short *)(local_184 * 0x606 + 0x3a + DAT_00638ba8) +
               *(short *)(local_184 * 0x606 + 0x2e + DAT_00638ba8) * 2;
          local_170 = (uint)*(short *)(&DAT_006b4802 +
                                      *(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0 +
                                      (uint)*(byte *)(local_184 * 0x606 + 0x26 + DAT_00638ba8) *
                                      0x90);
          *(uint *)(local_26c + local_184 * 6 + -4) =
               (local_170 / 100) * 2 -
               (uint)(int)*(short *)(local_184 * 0x606 + 0x5a2 + DAT_00638ba8) / 10;
          iVar5 = FUN_00511300(local_184);
          *(int *)(local_26c + local_184 * 6 + -4) =
               *(int *)(local_26c + local_184 * 6 + -4) + iVar5;
          iVar5 = FUN_005111e0(local_184);
          *(int *)(local_26c + local_184 * 6 + -4) =
               *(int *)(local_26c + local_184 * 6 + -4) - iVar5;
          if (*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) <= 50) {
            if (*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) <= 30) {
              if (10 < *(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8)) {
                *(int *)(local_26c + local_184 * 6 + -4) =
                     *(int *)(local_26c + local_184 * 6 + -4) +
                     (0x30 - *(short *)(local_184 * 0x606 + 0xc + DAT_00638ba8)) * 5;
              }
            }
            else {
              *(int *)(local_26c + local_184 * 6 + -4) =
                   *(int *)(local_26c + local_184 * 6 + -4) +
                   (0x30 - *(short *)(local_184 * 0x606 + 0xc + DAT_00638ba8)) * 0x14;
            }
          }
          else {
            *(int *)(local_26c + local_184 * 6 + -4) =
                 *(int *)(local_26c + local_184 * 6 + -4) +
                 (0x30 - *(short *)(local_184 * 0x606 + 0xc + DAT_00638ba8)) * 0x32;
          }
          if (*(short *)(local_184 * 0x606 + 0x502 + DAT_00638ba8) < 8) {
            *(int *)(local_26c + local_184 * 6 + -4) =
                 *(int *)(local_26c + local_184 * 6 + -4) +
                 ((int)*(short *)(local_c0 * 0x606 + 0x4fe + DAT_00638ba8) -
                 (int)*(short *)(local_184 * 0x606 + 0x4fe + DAT_00638ba8)) * 0x32;
          }
          if ((byte)(&DAT_0069f2a8)[*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] < 4
             ) {
            *(int *)(local_26c + local_184 * 6 + -4) =
                 *(int *)(local_26c + local_184 * 6 + -4) + 100;
          }
          if ((*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) < 0x23) &&
             (5 < (byte)(&DAT_0069f2a8)[*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]
             )) {
            *(int *)(local_26c + local_184 * 6 + -4) =
                 *(int *)(local_26c + local_184 * 6 + -4) + -0x32;
          }
          if (*(uint *)(local_26c + local_184 * 6 + -4) < 10) {
            pbVar2 = local_184 * 6 + -4 + local_26c;
            pbVar2[0] = 10;
            pbVar2[1] = 0;
            pbVar2[2] = 0;
            pbVar2[3] = 0;
          }
          *(int *)(local_26c + local_184 * 6 + -4) = -1 - *(int *)(local_26c + local_184 * 6 + -4);
        }
        qsort(&local_270,(int)(short)DAT_0066d26a,6,(void *)FUN_00511610);
        local_c = 0;
        for (local_184 = 0; (int)local_184 < 0x27; local_184 = local_184 + 1) {
          if ((*(byte *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) < 8) ||
             (*(byte *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) == '\x19')) {
            (local_c)++;
          }
        }
        *(_copy_148 *)(&DAT_0066d110) = *(_copy_148 *)((undefined4 *)(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94));
        local_288 = (uint)DAT_0066d192;
        local_17c = (uint)DAT_0066d193;
        local_14 = (uint)DAT_0066d194;
        local_cc = (uint)DAT_0066d196;
        iVar5 = rand();
        local_cc = local_cc + (iVar5 * 0x5dc) / 0x7fff;
        while (local_cc >= 1000) {
          local_cc = local_cc - 1000;
          local_14 = local_14 + 1;
          if (local_14 == 0x3c) {
            local_14 = 0;
            local_17c = local_17c + 1;
            if (local_17c == 0x3c) {
              local_17c = 0;
              local_288 = local_288 + 1;
            }
          }
        }
        uVar6 = ((local_288 * 0x3c + local_17c) * 0x3c + local_14) * 1000 + local_cc;
        for (local_184 = 0; (int)local_184 < (int)(short)DAT_0066d26a; local_184 = local_184 + 1) {
          if (*(short *)(local_184 * 0x606 + 0xc + DAT_00638ba8) == 0) {
            local_bc = *(char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
            break;
          }
        }
        memset(local_b8,0,0x9c);
        for (local_28c = 0; (int)local_28c < (int)(short)DAT_0066d26a; local_28c = local_28c + 1) {
          local_184 = (uint)local_26c[local_28c * 6];
          local_d0 = uVar6 + ((local_270 - *(int *)(local_26c + local_28c * 6 + -4)) * uVar6) /
                             uVar6;
          if ((((*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) != 0x82) &&
               (*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) != 0x80)) &&
              (*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) != 0x87)) &&
             ((*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) != 0x8e &&
              (*(byte *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) < 8)))) {
            if ((short)(ushort)*(char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) <= DAT_0066d252) {
              local_d0 = (((int)DAT_0066d252 -
                          (uint)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8)) * local_d0) /
                         (uint)(int)DAT_0066d252;
            }
            local_d0 = local_d0 +
                       (int)*(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) +
                       ((*(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                        (int)*(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                       (int)*(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000;
            local_cc = local_d0 % 1000;
            local_d0 = local_d0 / 1000;
            local_14 = local_d0 % 0x3c;
            local_d0 = local_d0 / 0x3c;
            local_17c = local_d0 % 0x3c;
            local_d0 = local_d0 / 0x3c;
            local_288 = local_d0 % 0x3c;
            iVar5 = rand();
            local_cc = local_cc + (iVar5 * 1000) / 0x7fff;
            while (local_cc >= 1000) {
              local_cc = local_cc - 1000;
              local_14 = local_14 + 1;
              if (local_14 == 0x3c) {
                local_14 = 0;
                local_17c = local_17c + 1;
                if (local_17c == 0x3c) {
                  local_17c = 0;
                  local_288 = local_288 + 1;
                }
              }
            }
            iVar5 = rand();
            local_14 = local_14 + (int)(iVar5 * local_28c * 5) / 0x7fff;
            while ((int)local_14 >= 60) {
              local_14 = local_14 - 0x3c;
              local_17c = local_17c + 1;
              if (local_17c == 0x3c) {
                local_17c = 0;
                local_288 = local_288 + 1;
              }
            }
            if (((byte)(&DAT_0069f2a8)[*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]
                 < 4) || (iVar5 = rand(), (iVar5 * 2) / 0x7fff != 0)) {
              if (5 < (byte)(&DAT_0069f2a8)
                            [*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]) {
                local_17c = local_17c + 1;
                if ((int)local_17c >= 60) {
                  local_17c = 0;
                  (*(unsigned short *)((char *)&local_288 + 0)) = (short)local_288 + 1;
                }
                local_17c = local_17c + 1;
                if ((int)local_17c >= 60) {
                  local_17c = 0;
                  (*(unsigned short *)((char *)&local_288 + 0)) = (short)local_288 + 1;
                }
                local_17c = local_17c + 1;
                if ((int)local_17c >= 60) {
                  local_17c = 0;
                  (*(unsigned short *)((char *)&local_288 + 0)) = (short)local_288 + 1;
                }
              }
            }
            else {
              local_17c = local_17c + 1;
              if (0x3b < (int)local_17c) {
                local_17c = 0;
                (*(unsigned short *)((char *)&local_288 + 0)) = (short)local_288 + 1;
              }
            }
            *(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) = (short)local_288;
            *(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8) = (short)local_17c;
            *(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8) = (short)local_14;
            *(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) = (short)local_cc;
            local_b8[local_184] = (uint)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
            *(undefined1 *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) = (undefined1)DAT_0066d252;
            *(undefined2 *)(local_184 * 0x606 + 6 + DAT_00638ba8) = 0x96;
          }
        }
        iVar5 = rand();
        local_28c = (iVar5 * 6) / 0x7fff + 6;
        if (local_bc != '\0') {
          iVar5 = rand();
          local_28c = (iVar5 * 5) / 0x7fff + 5;
        }
        for (local_184 = 0; (int)local_184 < (int)local_28c; local_184 = local_184 + 1) {
          do {
            iVar5 = rand();
            auStack_16c[local_184] = (iVar5 * (short)DAT_0066d26a) / 0x7fff;
          } while (*(short *)(auStack_16c[local_184] * 0x606 + 0x24 + DAT_00638ba8) == 0xe);
        }
        local_c8 = 0;
        for (local_184 = 0; (int)local_184 < 0x27; local_184 = local_184 + 1) {
          if ((((int)local_b8[local_184] < (int)DAT_0066d252) &&
              (*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) != 0x87)) &&
             (*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) != 0x8e)) {
            local_180 = (int)*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8);
            uVar6 = (uint)*(byte *)(local_184 * 0x606 + 0x26 + DAT_00638ba8);
            if ((&DAT_0069f98a)[local_180 * 0xe78] != '\0') {
              local_18 = (uint)(byte)(&DAT_0069f98a)[local_180 * 0xe78] * -1000000 + 90000000;
              if (*(uint *)(&DAT_0069f4ec +
                           (uint)(byte)(&DAT_006adb21)
                                       [*(short *)(local_184 * 0x606 + 0x22 + DAT_00638ba8) * 0xae]
                           * 0xe78) < local_18) {
                if (((&DAT_0069eb3b)[local_180 * 0xe78] == '\x01') &&
                   (*(ushort *)(&DAT_0069f62c + local_180 * 0xe78) < 0x32)) {
                  auStack_16c[local_c8] = local_184;
                  local_c8 = local_c8 + 1;
                }
                else if (((&DAT_0069eb3b)[local_180 * 0xe78] == '\x01') &&
                        (*(ushort *)(&DAT_0069f62a + local_180 * 0xe78) < 0x32)) {
                  auStack_16c[local_c8] = local_184;
                  local_c8 = local_c8 + 1;
                }
                else if (9 < (byte)(&DAT_006adb57)
                                   [*(short *)(local_184 * 0x606 + 0x22 + DAT_00638ba8) * 0xae]) {
                  auStack_16c[local_c8] = local_184;
                  local_c8 = local_c8 + 1;
                }
              }
              else {
                auStack_16c[local_c8] = local_184;
                local_c8 = local_c8 + 1;
              }
            }
            cVar4 = FUN_0051f8a0(local_184);
            if (cVar4 == '\x01') {
              auStack_16c[local_c8] = local_184;
              local_c8 = local_c8 + 1;
            }
            else {
              local_c4 = (short *)(&DAT_006b47ae + local_180 * 0x1b0 + uVar6 * 0x90);
              for (local_8 = 0; local_8 < 0x13; local_8 = local_8 + 1) {
                iVar5 = FUN_005115b0(local_180,uVar6,local_8);
                if (iVar5 == 0) {
                  local_c4 = local_c4 + 1;
                }
                else {
                  if (*local_c4 == 0) {
                    auStack_16c[local_c8] = local_184;
                    local_c8 = local_c8 + 1;
                    break;
                  }
                  local_c4 = local_c4 + 1;
                }
              }
            }
          }
        }
        if (8 < (int)(local_c - local_28c)) {
          for (local_184 = 0; (int)local_184 < (int)local_28c; local_184 = local_184 + 1) {
            local_14 = auStack_16c[local_184];
            if (((-1 < (int)local_14) && ((int)local_14 < 0x27)) &&
               ((DAT_0066d252 <= (short)(ushort)*(byte *)(local_14 * 0x606 + 0x21 + DAT_00638ba8) &&
                ((*(short *)(local_14 * 0x606 + 6 + DAT_00638ba8) == 0x96 &&
                 (*(short *)(local_14 * 0x606 + 6 + DAT_00638ba8) != 0x8e)))))) {
              local_174 = (int)DAT_0066d252 - local_b8[local_14];
              if (2 < (int)((int)DAT_0066d252 - local_b8[local_14])) {
                iVar5 = rand();
                local_174 = (iVar5 * local_174) / 0x7fff + 1;
              }
              if (local_174 < 1) {
                local_174 = 1;
              }
              *(char *)(local_14 * 0x606 + 0x21 + DAT_00638ba8) =
                   *(byte *)(local_14 * 0x606 + 0x21 + DAT_00638ba8) - (char)local_174;
              if (local_174 < 4) {
                iVar5 = rand();
                (&DAT_00647460)[local_14] = (char)((iVar5 << 4) / 0x7fff);
                if (((((&DAT_00647460)[local_14] == '\0') || ((&DAT_00647460)[local_14] == '\r')) ||
                    ((&DAT_00647460)[local_14] == '\x0e')) ||
                   (((&DAT_00647460)[local_14] == 'G' || ((&DAT_00647460)[local_14] == '\x10')))) {
                  (&DAT_00647460)[local_14] = 10;
                }
                *(undefined2 *)(local_14 * 0x606 + 6 + DAT_00638ba8) = 0x82;
              }
              local_d0 = ((int)*(short *)(local_14 * 0x606 + 0x4f0 + DAT_00638ba8) +
                         ((*(short *)(local_14 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                          (int)*(short *)(local_14 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                         (int)*(short *)(local_14 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000) -
                         ((uint)DAT_0066d190 +
                         ((uint)DAT_0066d18d * 0x3c + (uint)DAT_0066d18e) * 1000) * local_174;
              *(short *)(local_14 * 0x606 + 0x4f0 + DAT_00638ba8) =
                   (short)((unsigned int)local_d0 % 1000);
              *(short *)(local_14 * 0x606 + 0x4ee + DAT_00638ba8) =
                   (short)(((unsigned int)local_d0 / 1000) % 0x3c);
              *(short *)(local_14 * 0x606 + 0x4ec + DAT_00638ba8) =
                   (short)(((unsigned int)local_d0 / 60000) % 0x3c);
              *(short *)(local_14 * 0x606 + 0x4ea + DAT_00638ba8) =
                   (short)(((unsigned int)local_d0 / 3600000) % 0x3c);
              (local_c)--;
            }
          }
        }
        local_28c = 0;
        for (local_184 = 0; (int)local_184 < (int)(short)DAT_0066d26a; local_184 = local_184 + 1) {
          *(ushort *)(local_184 * 0x606 + 0x1a + DAT_00638ba8) =
               (ushort)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
          if (*(short *)(local_184 * 0x606 + 0x1a + DAT_00638ba8) == DAT_0066d252) {
            local_26c[local_28c * 6] = (byte)local_184;
            *(int *)(local_26c + local_28c * 6 + -4) =
                 (int)*(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) +
                 ((*(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                  (int)*(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                 (int)*(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000;
            local_28c = local_28c + 1;
          }
        }
        local_c = (byte)local_28c;
        qsort(&local_270,local_28c,6,(void *)FUN_00511610);
        for (local_184 = 0; (int)local_184 < (int)local_28c; local_184 = local_184 + 1) {
          *(short *)((uint)local_26c[local_184 * 6] * 0x606 + 0xc + DAT_00638ba8) = (short)local_184
          ;
        }
        if (local_bc == '\0') {
          local_184 = (uint)local_26c[0];
        }
        else if (DAT_0064745c == -1) {
          local_184 = (uint)DAT_0066d200;
        }
        else {
          local_184 = (uint)DAT_0064745c;
        }
        local_27c = (int)*(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) +
                    ((*(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                     (int)*(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                    (int)*(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000;
        if (local_c != DAT_0066d26a) {
          local_28c = 0;
          for (local_184 = 0; (int)local_184 < (int)(short)DAT_0066d26a; local_184 = local_184 + 1)
          {
            if (*(short *)(local_184 * 0x606 + 0x1a + DAT_00638ba8) != DAT_0066d252) {
              local_26c[local_28c * 6] = (byte)local_184;
              *(uint *)(local_26c + local_28c * 6 + -4) =
                   (int)DAT_0066d252 - (uint)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
              local_28c = local_28c + 1;
            }
          }
          qsort(&local_270,local_28c,6,(void *)FUN_00511610);
          local_10 = 0;
          local_c8 = 0;
          for (local_184 = 0; (int)local_184 < (int)local_28c; local_184 = local_184 + 1) {
            local_c8 = local_184;
            while ((local_c8 < (int)local_28c &&
                   (*(char *)(local_c8 * 0x606 + 0x21 + DAT_00638ba8) ==
                    *(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8)))) {
              local_10 = local_c8;
              *(int *)(local_26c + local_184 * 6 + -4) =
                   0x8000 - ((int)*(short *)(local_c8 * 0x606 + 0x4f0 + DAT_00638ba8) +
                            ((*(short *)(local_c8 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                             (int)*(short *)(local_c8 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                            (int)*(short *)(local_c8 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000);
              local_c8 = local_c8 + 1;
            }
            local_c8 = local_c8 + -1;
            if (local_10 != local_c8) {
              qsort(local_26c + local_184 * 6 + -4,local_10 - local_c8,6,(void *)FUN_00511610);
            }
          }
          for (local_184 = 0; (int)local_184 < (int)local_28c; local_184 = local_184 + 1) {
            *(ushort *)((uint)local_26c[local_184 * 6] * 0x606 + 0xc + DAT_00638ba8) =
                 (ushort)local_c + (short)local_184;
          }
        }
        for (local_184 = 0; (int)local_184 < (int)local_28c; local_184 = local_184 + 1) {
          if (*(short *)(local_184 * 0x606 + 0xc + DAT_00638ba8) == 0) {
            local_27c = (int)*(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) +
                        ((*(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                         (int)*(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                        (int)*(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000;
            break;
          }
        }
        uVar6 = (uint)DAT_0066d190 + ((uint)DAT_0066d18d * 0x3c + (uint)DAT_0066d18e) * 1000;
        for (local_184 = 0; (int)local_184 < (int)(short)DAT_0066d26a; local_184 = local_184 + 1) {
          if ((*(short *)(local_184 * 0x606 + 0x1a + DAT_00638ba8) == DAT_0066d252) &&
             (*(short *)(local_184 * 0x606 + 6 + DAT_00638ba8) == 0x96)) {
            local_d0 = (int)*(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) +
                       ((*(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) * 0x3c +
                        (int)*(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8)) * 0x3c +
                       (int)*(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8)) * 1000;
            if (local_27c < local_d0) {
              if ((5 < (byte)(&DAT_0069f2a8)
                             [*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]) &&
                 (*(short *)(local_184 * 0x606 + 0xc + DAT_00638ba8) < 4)) {
                *(char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) =
                     *(char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) + -2;
              }
              local_cc = local_d0 - local_27c;
              while (uVar6 < local_cc) {
                pcVar1 = (char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
                *pcVar1 = *pcVar1 + -1;
                local_cc = local_cc - uVar6;
                if ((*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) < 2) ||
                   (DAT_0066d252 <=
                    (short)(ushort)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8))) break;
              }
            }
            else if (local_27c != local_d0) {
              if (3 < (byte)(&DAT_0069f2a8)
                            [*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]) {
                *(char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) =
                     *(char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) + -2;
              }
              local_cc = local_27c - local_d0;
              while (uVar6 < local_cc) {
                pcVar1 = (char *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
                *pcVar1 = *pcVar1 + -1;
                local_cc = local_cc - uVar6;
                if ((*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) < 2) ||
                   (DAT_0066d252 <=
                    (short)(ushort)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8))) break;
              }
            }
            *(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8) =
                 (short)((unsigned int)local_d0 % 1000);
            *(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8) =
                 (short)(((unsigned int)local_d0 / 1000) % 0x3c);
            *(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8) =
                 (short)(((unsigned int)local_d0 / 60000) % 0x3c);
            *(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8) =
                 (short)(((unsigned int)local_d0 / 3600000) % 0x3c);
          }
        }
        for (local_184 = 0; (int)local_184 < (int)(short)DAT_0066d26a; local_184 = local_184 + 1) {
          *(undefined2 *)(&DAT_00651256 + local_184 * 0xe) =
               *(undefined2 *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8);
          *(undefined2 *)(&DAT_00651258 + local_184 * 0xe) =
               *(undefined2 *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8);
          *(undefined2 *)(&DAT_0065125a + local_184 * 0xe) =
               *(undefined2 *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8);
          *(undefined2 *)(&DAT_0065125c + local_184 * 0xe) =
               *(undefined2 *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8);
          *(ushort *)(&DAT_00651254 + local_184 * 0xe) =
               (ushort)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8);
          *(undefined2 *)(&DAT_00651250 + local_184 * 0xe) =
               *(undefined2 *)(local_184 * 0x606 + 0x22 + DAT_00638ba8);
          *(undefined2 *)(&DAT_00651252 + local_184 * 0xe) =
               *(undefined2 *)(local_184 * 0x606 + 0x24 + DAT_00638ba8);
        }
        for (local_184 = 0; (int)local_184 < 0x27; local_184 = local_184 + 1) {
          if ((*(byte *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) < 8) ||
             (*(char *)(local_184 * 0x606 + 0x514 + DAT_00638ba8) == '\x19')) {
            FUN_00522da0(&DAT_0069cbb0,local_184,
                         (int)*(short *)(local_184 * 0x606 + 0x4ea + DAT_00638ba8),
                         (int)*(short *)(local_184 * 0x606 + 0x4ec + DAT_00638ba8),
                         (int)*(short *)(local_184 * 0x606 + 0x4ee + DAT_00638ba8),
                         (int)*(short *)(local_184 * 0x606 + 0x4f0 + DAT_00638ba8),
                         *(undefined1 *)(local_184 * 0x606 + 0x21 + DAT_00638ba8));
            for (local_8 = 0; local_8 < 0x13; local_8 = local_8 + 1) {
              iVar5 = FUN_005115b0((int)*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8),
                                   *(undefined1 *)(local_184 * 0x606 + 0x26 + DAT_00638ba8),local_8)
              ;
              if ((iVar5 != 0) &&
                 ((&DAT_0069eb3b)[*(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] ==
                  '\x01')) {
                local_c4 = (short *)(&DAT_006b47ae +
                                    (uint)*(byte *)(local_184 * 0x606 + 0x26 + DAT_00638ba8) * 0x90
                                    + *(short *)(local_184 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0 +
                                    local_8 * 2);
                local_178 = (uint)*(byte *)(local_184 * 0x606 + 0x21 + DAT_00638ba8) -
                            local_b8[local_184];
                if (local_8 < 8) {
                  sVar3 = *local_c4;
                  iVar5 = rand();
                  *local_c4 = sVar3 - ((short)local_178 + (short)((iVar5 * 0xf) / 0x7fff));
                }
                else if (10 < local_8) {
                  sVar3 = *local_c4;
                  iVar5 = rand();
                  *local_c4 = sVar3 - ((short)((iVar5 * 5) / 0x7fff) + (short)(local_178 / 2));
                }
                if (*local_c4 < 0) {
                  *local_c4 = 0;
                }
              }
            }
          }
        }
        FUN_00521730();
      }
      else {
        if (DAT_0064745c != -1) {
          local_184 = (uint)DAT_0064745c;
          *(short *)(local_184 * 0x606 + 4 + DAT_00638ba8) = DAT_006811a0 * 2;
          *(undefined2 *)(local_184 * 0x606 + 6 + DAT_00638ba8) = 0x87;
          (&DAT_00647460)[local_184] = 0;
        }
        FUN_0050f5f0(local_184);
      }
    }
    else {
      FUN_0050ffe0(local_184);
    }
  }
}
