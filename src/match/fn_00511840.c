// MATCH: exact
// Oracle function at virtual address 0x00511840. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_006adb2c;
extern char DAT_006adb34;
int FUN_0049d630(void);

void FUN_00511840(unsigned int param_1,int param_2)

{
  byte *pbVar1;
  int iVar2;
  int local_c;
  
  pbVar1 = (byte *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x50d);
  iVar2 = 0;
  if (param_2 < 0) {
    param_2 = 0;
  }
  *(short *)(DAT_00645d00 * 0x606 + param_1 * 2 - -0x6e + DAT_00638ba8) = (short)param_2;
  if (*pbVar1 != 100) {
    local_c = (int)*(short *)(DAT_00645d00 * 0x606 - -0x6e + DAT_00638ba8);
    if (local_c < *(short *)(DAT_00645d00 * 0x606 - -0x70 + DAT_00638ba8)) {
      local_c = (int)*(short *)(DAT_00645d00 * 0x606 - -0x70 + DAT_00638ba8);
    }
    if (local_c < *(short *)(DAT_00645d00 * 0x606 - -0x72 + DAT_00638ba8)) {
      local_c = (int)*(short *)(DAT_00645d00 * 0x606 - -0x72 + DAT_00638ba8);
    }
    iVar2 = (int)(char)(&DAT_006adb34)
                       [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] < (int)(char)(&DAT_006adb2c)
                         [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] ? (int)(char)(&DAT_006adb34)
                       [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] : (int)(char)(&DAT_006adb2c)
                         [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae];
    iVar2 = iVar2 * 3;
    iVar2 = iVar2 + 0x17;
    if ((iVar2 < local_c) && ((int)(uint)*pbVar1 < iVar2)) {
      *pbVar1 = local_c - iVar2;
    }
  }
  FUN_0049d630((int)DAT_00645d00);
}
