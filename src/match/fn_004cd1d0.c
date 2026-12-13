// MATCH: exact
// Oracle function at virtual address 0x004cd1d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d254;
extern unsigned char DAT_0069d256;
extern unsigned char DAT_0069d25a;
extern unsigned char DAT_0069d27c;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac51a;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad18a;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
int strcpy();

void FUN_004cd1d0(int param_1,int param_2,int param_3)

{
  char *iVar1;
  
  iVar1 = (&DAT_0069eb30 + param_1 * 0xe78 + (param_2 + -4) * 0x34) + 0x3b4;
  switch(param_2) {
  case 4:
    (&DAT_006b3d32)[param_3 * 0x4c] = (&DAT_006b3d31)[param_3 * 0x4c];
    *(undefined4 *)(&DAT_006b3d34 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 2);
    *(undefined4 *)(&DAT_006b3d44 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 8);
    *(undefined4 *)(&DAT_006b3d48 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 0xc);
    (&DAT_006b3d3c)[param_3 * 0x4c] = iVar1[6];
    *(uint *)(&DAT_006b3d38 + param_3 * 0x4c) = (uint)(byte)(&DAT_006b3d3c)[param_3 * 0x4c];
    (&DAT_006b3d31)[param_3 * 0x4c] = (undefined1)param_1;
    (&DAT_006b3d6a)[param_3 * 0x4c] = 0;
    strcpy(&DAT_006b10e0 + (char)(&DAT_006b3d30)[param_3 * 0x4c] * 0x14,iVar1 + 0x12);
    break;
  case 5:
    (&DAT_006ac4e2)[param_3 * 0x4c] = (&DAT_006ac4e1)[param_3 * 0x4c];
    *(undefined4 *)(&DAT_006ac4e4 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 2);
    *(undefined4 *)(&DAT_006ac4f4 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 8);
    *(undefined4 *)(&DAT_006ac4f8 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 0xc);
    (&DAT_006ac4ec)[param_3 * 0x4c] = iVar1[6];
    *(uint *)(&DAT_006ac4e8 + param_3 * 0x4c) = (uint)(byte)(&DAT_006ac4ec)[param_3 * 0x4c];
    (&DAT_006ac4e1)[param_3 * 0x4c] = (undefined1)param_1;
    (&DAT_006ac51a)[param_3 * 0x4c] = 0;
    strcpy(&DAT_006aceb0 + (char)(&DAT_006ac4e0)[param_3 * 0x4c] * 0x14,iVar1 + 0x12);
    break;
  case 6:
    (&DAT_006ad152)[param_3 * 0x4c] = (&DAT_006ad151)[param_3 * 0x4c];
    *(undefined4 *)(&DAT_006ad154 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 2);
    *(undefined4 *)(&DAT_006ad164 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 8);
    *(undefined4 *)(&DAT_006ad168 + param_3 * 0x4c) = *(undefined4 *)(iVar1 + 0xc);
    (&DAT_006ad15c)[param_3 * 0x4c] = iVar1[6];
    *(uint *)(&DAT_006ad158 + param_3 * 0x4c) = (uint)(byte)(&DAT_006ad15c)[param_3 * 0x4c];
    (&DAT_006ad151)[param_3 * 0x4c] = (undefined1)param_1;
    (&DAT_006ad18a)[param_3 * 0x4c] = 0;
    strcpy(&DAT_0069dc50 + (char)(&DAT_006ad150)[param_3 * 0x4c] * 0x14,iVar1 + 0x12);
    break;
  case 7:
    (&DAT_0069d242)[param_3 * 0x4e] = (&DAT_0069d241)[param_3 * 0x4e];
    *(undefined4 *)(&DAT_0069d244 + param_3 * 0x4e) = *(undefined4 *)(iVar1 + 2);
    (&DAT_0069d254)[param_3 * 0x4e] = iVar1[8];
    *(undefined4 *)(&DAT_0069d256 + param_3 * 0x4e) = *(undefined4 *)(iVar1 + 8);
    *(undefined4 *)(&DAT_0069d25a + param_3 * 0x4e) = *(undefined4 *)(iVar1 + 0xc);
    (&DAT_0069d24c)[param_3 * 0x4e] = iVar1[6];
    *(uint *)(&DAT_0069d248 + param_3 * 0x4e) = (uint)(byte)(&DAT_0069d24c)[param_3 * 0x4e];
    (&DAT_0069d241)[param_3 * 0x4e] = (undefined1)param_1;
    (&DAT_0069d27c)[param_3 * 0x4e] = 0;
    strcpy(&DAT_006b30e0 + (char)(&DAT_0069d240)[param_3 * 0x4e] * 0x14,iVar1 + 0x12);
    break;
  }
}
