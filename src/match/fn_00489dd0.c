// MATCH: exact
// Oracle function at virtual address 0x00489dd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645d00;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned short DAT_0067d82c;
int FUN_0048a090(byte param_1);
int FUN_004a1f20(int param_1,int param_2);

void FUN_00489dd0(int param_1,int param_2)

{
  struct {
    int result;
    int unused_c;
    int original;
    int unused_4;
  } f;

  f.unused_4 = 0;
  f.unused_c = 0;
  f.original = (short)DAT_00645d00;
  if (param_2 == 0x10) {
    return;
  }
  DAT_00645d00 = 0xffff;
  f.result = FUN_004a1f20(param_1,param_2);
  DAT_00645d00 = (short)f.original;
  if (f.result == -1) {
    param_1 = 2;
    DAT_00645d00 = 0xffff;
    f.result = FUN_004a1f20(param_1,param_2);
    DAT_00645d00 = (short)f.original;
    if (f.result == -1) {
      return;
    }
  }
  ++DAT_0067d82c;
  if ((*(short *)(f.result * 0x606 + 6 + DAT_00638ba8) == 0x87) || ((DAT_0066e508 & 8) != 0)) {
    FUN_0048a090(f.result);
  }
  if (DAT_0066dc37 == 1) {
    *(undefined1 *)(f.result * 0x606 + 0x5e + DAT_00638ba8) = 0x12;
    *(undefined1 *)(f.result * 0x606 + 0x5f + DAT_00638ba8) = 0xff;
    *(undefined1 *)(f.result * 0x606 + 0x60 + DAT_00638ba8) = 0xff;
    *(undefined1 *)(f.result * 0x606 + 0x61 + DAT_00638ba8) = 0xff;
    *(undefined2 *)(f.result * 0x606 + 0x1e + DAT_00638ba8) = 0x3c;
  }
  else {
    *(undefined1 *)(f.result * 0x606 + 0x5e + DAT_00638ba8) = 3;
    *(undefined1 *)(f.result * 0x606 + 0x5f + DAT_00638ba8) = 6;
    *(undefined1 *)(f.result * 0x606 + 0x60 + DAT_00638ba8) = 9;
    *(undefined2 *)(f.result * 0x606 + 0x1e + DAT_00638ba8) = 0xc;
  }
  *(ushort *)(f.result * 0x606 + 0x74 + DAT_00638ba8) =
       (ushort)((int)*(short *)(f.result * 0x606 + 0x74 + DAT_00638ba8) & -0x11);
  *(undefined2 *)(f.result * 0x606 + 6 + DAT_00638ba8) = 0x85;
  ++(&DAT_006515fa)[param_2 * 0x62];
}
