// MATCH: exact
// Oracle function at virtual address 0x00485b50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_0066d26a;
extern int DAT_00715090;
extern int DAT_00717610;
extern int _DAT_00645fcc;
int FUN_00406e20(byte param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00485500(void);
int FUN_00485690(undefined4 param_1);
undefined4 FUN_00485fc0(int param_1);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);
int FUN_00527180(int param_1);


void FUN_00485b50(void)

{
  struct frame {
    int selection;
    int threshold;
    int baseline;
    int original;
  } f;
  
  _asm mov eax, dword ptr _DAT_00645fcc
  _asm test eax, eax
  _asm jg ORIGINAL_KEEP
  _asm xor eax, eax
ORIGINAL_KEEP:
  _asm mov dword ptr [ebp - 4], eax
  f.selection = 0;
  f.threshold = 0;
  FUN_004f86d0(0);
  FUN_00406e20(4);
  if (DAT_00715090 == 0) {
    _DAT_00645fcc = -1;
    DAT_00717610 = 1;
    FUN_00485500();
  }
  else if (DAT_00715090 == 0x3df) {
    f.baseline = FUN_00527180(f.original);
    f.threshold = -1;
    for (_DAT_00645fcc = 0; _DAT_00645fcc < DAT_0066d26a; _DAT_00645fcc = _DAT_00645fcc + 1) {
      if (FUN_00485fc0(_DAT_00645fcc) != 0) {
        if (FUN_00527180(_DAT_00645fcc) < f.baseline) {
          if (f.threshold < FUN_00527180(_DAT_00645fcc)) {
            f.selection = _DAT_00645fcc;
            f.threshold = (int)*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8);
          }
        }
      }
    }
    if (f.threshold == -1) {
      f.selection = f.original;
    }
    FUN_00485690(f.selection);
  }
  else if (DAT_00715090 == 0x3e0) {
    f.threshold = 9999;
    f.baseline = FUN_00527180(f.original);
    for (_DAT_00645fcc = 0; _DAT_00645fcc < DAT_0066d26a; _DAT_00645fcc = _DAT_00645fcc + 1) {
      if (FUN_00485fc0(_DAT_00645fcc) != 0) {
        if (f.baseline < FUN_00527180(_DAT_00645fcc)) {
          if (FUN_00527180(_DAT_00645fcc) < f.threshold) {
            f.selection = _DAT_00645fcc;
            f.threshold = (int)*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8);
          }
        }
      }
    }
    if (f.threshold == 9999) {
      f.selection = f.original;
    }
    FUN_00485690(f.selection);
  }
  else if (DAT_00715090 == 3) {
    f.threshold = -1;
    for (_DAT_00645fcc = 0; _DAT_00645fcc < DAT_0066d26a; _DAT_00645fcc = _DAT_00645fcc + 1) {
      if (((FUN_00485fc0(_DAT_00645fcc) != 0) &&
          (((*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8)) | 0) <
           *(short *)(f.original * 0x606 + 0xc + DAT_00638ba8))) &&
         (f.threshold < *(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8))) {
        f.selection = _DAT_00645fcc;
        f.threshold = *(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8);
      }
    }
    if (f.threshold == -1) {
      f.selection = f.original;
    }
    FUN_00485690(f.selection);
  }
  else if (DAT_00715090 == 4) {
    f.threshold = 9999;
    for (_DAT_00645fcc = 0; _DAT_00645fcc < DAT_0066d26a; _DAT_00645fcc = _DAT_00645fcc + 1) {
      if (((FUN_00485fc0(_DAT_00645fcc) != 0) &&
          (*(short *)(f.original * 0x606 + 0xc + DAT_00638ba8) <
           ((*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8)) | 0))) &&
         (*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8) < f.threshold)) {
        f.selection = _DAT_00645fcc;
        f.threshold = *(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8);
      }
    }
    if (f.threshold == 9999) {
      f.selection = f.original;
    }
    FUN_00485690(f.selection);
  }
  if (_DAT_00645fcc == -1) {
    FUN_0044d6a0(0,0,0x280,0x1cc);
    FUN_004f5770(FUN_004f58c0(1));
  }
  FUN_004f8830();
}
