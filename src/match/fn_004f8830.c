// MATCH: exact
// Oracle function at virtual address 0x004f8830. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0058aae0;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_005b0140;
extern unsigned char DAT_005b0170;
extern unsigned char DAT_005b01a0;
extern unsigned char DAT_005b01d0;
extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_0071b33c;
extern unsigned char DAT_0071b344;
int FUN_004f50e0(int param_1);
int FUN_004f81f0(int param_1);

int FUN_004f8830(void)

{
  int iVar1;
  
  if (DAT_0071b344 != 0) {
    --DAT_0071b344;
    if (*(int *)(&DAT_005b01a0 + (uint)DAT_0071b344 * 4) == 0) {
      MessageBeep(0);
      return DAT_0071b33c;
    }
    iVar1 = *(int *)(&DAT_0058aae0 + (uint)DAT_0071b344 * 4);
    if ((IsWindowVisible(*(HWND *)((int)&DAT_0058abcc + iVar1 * 0x555a)) != 0) || (iVar1 == 0)) {
      DAT_0071b33c = iVar1;
      DAT_00713d40 = *(undefined4 *)(&DAT_005b01d0 + (uint)DAT_0071b344 * 4);
      DAT_006f7380 = *(undefined4 *)(&DAT_005b0140 + (uint)DAT_0071b344 * 4);
      DAT_006dd4f4 = *(undefined4 *)(&DAT_005b0170 + (uint)DAT_0071b344 * 4);
      DAT_006b75f0 = *(undefined4 *)(&DAT_005b01a0 + (uint)DAT_0071b344 * 4);
      FUN_004f81f0(DAT_0071b33c);
    }
    else {
      FUN_004f50e0(0);
    }
  }
  else {
    MessageBeep(0x30);
  }
  return DAT_0071b33c;
}
