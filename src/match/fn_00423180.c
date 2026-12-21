// MATCH: partial (masked 87.1%, 94 differ)
// Oracle function at virtual address 0x00423180. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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

extern int DAT_0069c998;
extern char DAT_0069d241;
extern char DAT_0069d244;
extern unsigned char DAT_0069d24c;
extern char DAT_0069d24e;
extern unsigned char DAT_0069d250;
extern char DAT_0069d252;
extern char DAT_0069d256;
extern char DAT_0069d25a;
extern char DAT_0069ed00;
extern unsigned char DAT_0069f2a2;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2a8;
extern char DAT_0069f2b5;
extern char DAT_0069f2d6;
extern char DAT_0069f2f7;
extern char DAT_0069f318;
extern char DAT_006ac4e1;
extern char DAT_006ac4e4;
extern unsigned char DAT_006ac4ec;
extern char DAT_006ac4ee;
extern char DAT_006ac4f0;
extern char DAT_006ac4f2;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char DAT_006ad151;
extern char DAT_006ad154;
extern unsigned char DAT_006ad15c;
extern char DAT_006ad15e;
extern char DAT_006ad160;
extern char DAT_006ad162;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char DAT_006b3d31;
extern char DAT_006b3d34;
extern unsigned char DAT_006b3d3c;
extern char DAT_006b3d3e;
extern char DAT_006b3d40;
extern char DAT_006b3d42;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern int DAT_006b74a8;
extern int DAT_006b74b0;
extern int DAT_006b74b8;
extern int DAT_006b74d0;
extern short DAT_006dc7e0;
extern char DAT_006e9328;
int FUN_0041de80(undefined4 param_1,int param_2);
int FUN_0041e2a0(void);

undefined4
FUN_00423180(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7)

{
  undefined4 uVar1;
  int iVar2;
  int local_2c;
  int local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  byte *local_c;
  int local_8;
  
  FUN_0041e2a0();
  switch(param_2) {
  case 4:
    local_c = &DAT_0069f2b5 + param_1 * 0xe78 + param_3;
    local_14 = *(int *)(&DAT_006b3d34 + param_3 * 0x4c);
    local_24 = (uint)(byte)(&DAT_006b3d3c)[param_3 * 0x4c];
    local_20 = (int)(char)(&DAT_006b3d31)[param_3 * 0x4c];
    local_2c = *(int *)(&DAT_006b3d44 + param_3 * 0x4c);
    local_18 = *(int *)(&DAT_006b3d48 + param_3 * 0x4c);
    local_28 = (int)*(short *)(&DAT_006b3d42 + param_3 * 0x4c);
    local_8 = (int)(char)(&DAT_006b3d40)[param_3 * 0x4c];
    local_10 = (int)*(short *)(&DAT_006b3d3e + param_3 * 0x4c);
    break;
  case 5:
    local_c = &DAT_0069f2f7 + param_1 * 0xe78 + param_3;
    local_14 = *(int *)(&DAT_006ac4e4 + param_3 * 0x4c);
    local_24 = (uint)(byte)(&DAT_006ac4ec)[param_3 * 0x4c];
    local_20 = (int)(char)(&DAT_006ac4e1)[param_3 * 0x4c];
    local_2c = *(int *)(&DAT_006ac4f4 + param_3 * 0x4c);
    local_18 = *(int *)(&DAT_006ac4f8 + param_3 * 0x4c);
    local_28 = (int)*(short *)(&DAT_006ac4f2 + param_3 * 0x4c);
    local_8 = (int)(char)(&DAT_006ac4f0)[param_3 * 0x4c];
    local_10 = (int)*(short *)(&DAT_006ac4ee + param_3 * 0x4c);
    break;
  case 6:
    local_c = &DAT_0069f2d6 + param_1 * 0xe78 + param_3;
    local_14 = *(int *)(&DAT_006ad154 + param_3 * 0x4c);
    local_24 = (uint)(byte)(&DAT_006ad15c)[param_3 * 0x4c];
    local_20 = (int)(char)(&DAT_006ad151)[param_3 * 0x4c];
    local_2c = *(int *)(&DAT_006ad164 + param_3 * 0x4c);
    local_18 = *(int *)(&DAT_006ad168 + param_3 * 0x4c);
    local_28 = (int)*(short *)(&DAT_006ad162 + param_3 * 0x4c);
    local_8 = (int)(char)(&DAT_006ad160)[param_3 * 0x4c];
    local_10 = (int)*(short *)(&DAT_006ad15e + param_3 * 0x4c);
    break;
  case 7:
    local_c = &DAT_0069f318 + param_1 * 0xe78 + param_3;
    local_14 = *(int *)(&DAT_0069d244 + param_3 * 0x4e);
    local_24 = (uint)(byte)(&DAT_0069d24c)[param_3 * 0x4e];
    local_20 = (int)(char)(&DAT_0069d241)[param_3 * 0x4e];
    local_2c = *(int *)(&DAT_0069d256 + param_3 * 0x4e);
    local_18 = *(int *)(&DAT_0069d25a + param_3 * 0x4e);
    local_28 = (int)*(short *)(&DAT_0069d252 + param_3 * 0x4e);
    local_8 = (int)(char)(&DAT_0069d250)[param_3 * 0x4e];
    local_10 = (int)*(short *)(&DAT_0069d24e + param_3 * 0x4e);
    break;
  }
  if (*local_c < 3) {
    DAT_0069c998 = (uint)(1 < *local_c);
    *local_c = *local_c + 1;
    if (param_5 < 6) {
      if (param_1 == local_20) {
        if ((local_14 + 0) < param_4) {
          DAT_006e9328 = (char)param_2;
          FUN_0041e2a0();
          iVar2 = ((int)(uint)(byte)(&DAT_0069f2a6)[local_20 * 0xe78] >> 2) * (DAT_006b74b0 >> 2);
          if (param_4 < ((int)(iVar2 + (iVar2 >> 0x1f & 0x1fU)) >> 5) + DAT_006b74a8) {
            uVar1 = 7;
          }
          else {
            iVar2 = ((uint)(byte)(&DAT_0069f2a6)[local_20 * 0xe78] -
                    (uint)(byte)(&DAT_0069f2a8)[local_20 * 0xe78]) + 1;
            if ((iVar2 > 0) && (((iVar2 * 5 + 100) * local_14) / 100 > param_4)) {
              uVar1 = 1;
            }
            else {
              uVar1 = 0;
            }
          }
        }
        else {
          uVar1 = 7;
        }
      }
      else if (param_4 < (local_14 + 0)) {
        if ((param_4 * 100) / 0x5a >= local_14) {
          uVar1 = 7;
        }
        else {
          if ((param_4 * 100) / 0x4b < local_14) {
            if (local_28 < 2) {
              uVar1 = 9;
            }
            else {
              uVar1 = 1;
            }
          }
          else {
            uVar1 = 8;
          }
        }
      }
      else {
        if (param_1 == local_20) {
          if (param_5 < 1) {
            return 10;
          }
          if ((param_6 < local_2c) || (param_7 < local_18)) {
            return 5;
          }
        }
        if (param_5 < 1) {
          uVar1 = 2;
        }
        else {
          switch(local_28) {
          case 0:
            local_1c = 0x32;
            break;
          case 1:
            local_1c = 100;
            break;
          case 2:
            local_1c = 0x66;
            break;
          case 3:
            local_1c = 0x69;
            break;
          case 4:
            local_1c = 0x6e;
            break;
          }
          if (param_1 == 0xd) {
            local_1c = local_8 * 0x14 + 0x14;
          }
          iVar2 = local_1c +
                  ((uint)(byte)(&DAT_0069f2a6)[local_20 * 0xe78] -
                  (uint)(byte)(&DAT_0069f2a6)[param_1 * 0xe78]) * 10;
          if (iVar2 < 2) {
            iVar2 = 1;
          }
          if (param_4 <= (local_14 * iVar2) / 100) {
            if (local_28 >= 2) {
              return 8;
            }
            if (1 < local_28) {
              iVar2 = FUN_0041de80(local_20,param_2);
              if (FUN_0041de80(param_1,param_2) <= iVar2) {
                return 6;
              }
            }
          }
          if ((int)((uint)(byte)(&DAT_0069f2a6)[param_1 * 0xe78] -
                   (uint)(byte)(&DAT_0069f2a6)[local_20 * 0xe78]) < 6) {
            if (2 < local_28) {
              local_1c = 2;
              if (((byte)(&DAT_0069f2a6)[local_20 * 0xe78] + 0) < (byte)(&DAT_0069f2a6)[param_1 * 0xe78])
              {
                local_1c = 3;
              }
              if (param_5 < local_1c) {
                return 3;
              }
            }
            if ((byte)(&DAT_0069f2a6)[local_20 * 0xe78] < 3) {
              DAT_006e9328 = (char)param_2;
              FUN_0041e2a0();
              if (param_2 == 7) {
                if ((param_6 < 10) &&
                   ((uint)(*(int *)(&DAT_0069ed00 + local_20 * 0xe78) * param_6) / 100 <
                    (uint)((DAT_006b74b8 * 0x4b) / 100))) {
                  return 5;
                }
              }
              else if ((param_6 < (DAT_006b74b8 * 0x4b) / 100) ||
                      (param_7 < (DAT_006b74d0 * 0x4b) / 100)) {
                return 5;
              }
            }
            if ((DAT_006e9328 == '\a') || ((local_2c <= param_6 && (local_18 <= param_7)))) {
              if ((byte)(&DAT_0069f2a2)[DAT_006dc7e0 * 0xe78] <= 5) {
                if (local_10 < 0x41) {
                  uVar1 = 0;
                }
                else {
                  uVar1 = 0xd;
                }
              }
              else {
                uVar1 = 0xc;
              }
            }
            else {
              uVar1 = 5;
            }
          }
          else {
            uVar1 = 4;
          }
        }
      }
    }
    else {
      uVar1 = 0xe;
    }
  }
  else if ((param_1 == local_20) && (local_24 == 0)) {
    uVar1 = 0x47;
  }
  else {
    uVar1 = 0xffffffff;
  }
}
