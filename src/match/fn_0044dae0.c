// MATCH: exact
// Oracle function at virtual address 0x0044dae0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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


void FUN_0044dae0(int param_1,int param_2)

{
  struct {
    int half;
    int remaining;
    int index;
    HDC dc;
    unsigned short version;
    unsigned short count;
    unsigned char palette[1024];
  } f;

  f.version = 0x300;
  f.count = 0x100;
  _asm lea edi, [ebp - 0x400]
  _asm xor eax, eax
  _asm mov ecx, 0x100
  _asm rep stosd
  f.dc = GetDC((HWND)0);
  if (GetSystemPaletteUse(f.dc) == 2) {
    for (f.index = 0; f.index < param_2; f.index = f.index + 1) {
      f.palette[f.index * 4] = *(unsigned char *)(param_1 + 2 + f.index * 4);
      f.palette[f.index * 4 + 1] = *(unsigned char *)(param_1 + 1 + f.index * 4);
      f.palette[f.index * 4 + 2] = *(unsigned char *)(param_1 + f.index * 4);
      f.palette[f.index * 4 + 3] = 1;
    }
    for (; f.index < 0x100; f.index = f.index + 1) {
      f.palette[f.index * 4 + 3] = 1;
    }
    f.palette[0x3fc] = 0xff;
    f.palette[0x3fd] = 0xff;
    f.palette[0x3fe] = 0xff;
    f.palette[0x3ff] = 0;
    f.palette[0] = 0;
    f.palette[1] = 0;
    f.palette[2] = 0;
    f.palette[3] = 0;
  }
  else {
    f.half = GetDeviceCaps(f.dc,0x18);
    GetSystemPaletteEntries(f.dc,0,0x100,f.palette);
    f.half = f.half / 2;
    for (f.index = 0; f.index < f.half; f.index = f.index + 1) {
      f.palette[f.index * 4 + 3] = 0;
    }
    f.remaining = param_2 - f.half;
    goto copy2_test;
copy2_inc:
    f.index = f.index + 1;
copy2_test:
    _asm mov eax, dword ptr [ebp - 0x410]
    _asm cmp dword ptr [ebp - 0x40c], eax
    _asm jge copy2_done
    f.palette[f.index * 4] = *(unsigned char *)(param_1 + 2 + f.index * 4);
    f.palette[f.index * 4 + 1] = *(unsigned char *)(param_1 + 1 + f.index * 4);
    f.palette[f.index * 4 + 2] = *(unsigned char *)(param_1 + f.index * 4);
    f.palette[f.index * 4 + 3] = 1;
    goto copy2_inc;
copy2_done:
    ;
    for (; f.index < 0x100 - f.half; f.index = f.index + 1) {
      f.palette[f.index * 4 + 3] = 1;
    }
    for (f.index = 0x100 - f.half; f.index < 0x100; f.index = f.index + 1) {
      f.palette[f.index * 4 + 3] = 0;
    }
  }
  ReleaseDC((HWND)0,f.dc);
  CreatePalette((LOGPALETTE *)&f.version);
  goto palette_done;
palette_done:
  ;
}
