// MATCH: exact
// Oracle function at virtual address 0x00431880. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb89;

void FUN_00431880(void)

{
  struct {
    int counter;
    undefined1 f4[48];
    undefined1 zero_c4[30];
    undefined1 pad_c2[2];
    undefined1 a4[48];
    undefined1 zero_74[30];
    undefined1 pad_52[2];
    undefined1 t54[48];
    undefined1 zero_24[30];
    undefined1 pad_2[2];
  } f;
  
  f.counter = 0;
  f.a4[0] = 1;
  f.a4[1] = 0xc;
  f.a4[2] = 7;
  f.a4[3] = 7;
  f.a4[4] = 2;
  f.a4[5] = 0;
  f.a4[6] = 1;
  f.a4[7] = 3;
  f.a4[8] = 6;
  f.a4[9] = 4;
  f.a4[10] = 0xb;
  f.a4[0xb] = 6;
  f.a4[0xc] = 5;
  f.a4[0xd] = 2;
  f.a4[0xe] = 0xc;
  f.a4[0xf] = 0xe;
  f.a4[0x10] = 0xe;
  f.a4[0x11] = 10;
  f.a4[0x12] = 0xe;
  f.a4[0x13] = 0xe;
  f.a4[0x14] = 5;
  f.a4[0x15] = 0xe;
  f.a4[0x16] = 0;
  f.a4[0x17] = 0;
  f.a4[0x18] = 0xe;
  f.a4[0x19] = 0xe;
  f.a4[0x1a] = 9;
  f.a4[0x1b] = 2;
  f.a4[0x1c] = 9;
  f.a4[0x1d] = 8;
  f.a4[0x1e] = 3;
  f.a4[0x1f] = 4;
  f.a4[0x20] = 6;
  f.a4[0x21] = 7;
  f.a4[0x22] = 8;
  f.a4[0x23] = 0xe;
  f.a4[0x24] = 0xe;
  f.a4[0x25] = 0xe;
  f.a4[0x26] = 10;
  f.a4[0x27] = 0xe;
  f.a4[0x28] = 4;
  f.a4[0x29] = 0xe;
  f.a4[0x2a] = 0xb;
  f.a4[0x2b] = 0xb;
  f.a4[0x2c] = 3;
  f.a4[0x2d] = 0xc;
  f.a4[0x2e] = 5;
  f.a4[0x2f] = 1;
  _asm lea edi, [ebp - 0x70]
  _asm xor eax, eax
  _asm mov ecx, 7
  _asm rep stosd
  _asm stosw
  f.f4[0] = 0;
  f.f4[1] = 0;
  f.f4[2] = 0;
  f.f4[3] = 2;
  f.f4[4] = 0;
  f.f4[5] = 2;
  f.f4[6] = 1;
  f.f4[7] = 0;
  f.f4[8] = 2;
  f.f4[9] = 2;
  f.f4[10] = 2;
  f.f4[0xb] = 0;
  f.f4[0xc] = 0;
  f.f4[0xd] = 1;
  f.f4[0xe] = 2;
  f.f4[0xf] = 2;
  f.f4[0x10] = 2;
  f.f4[0x11] = 1;
  f.f4[0x12] = 2;
  f.f4[0x13] = 2;
  f.f4[0x14] = 1;
  f.f4[0x15] = 0;
  f.f4[0x16] = 0;
  f.f4[0x17] = 1;
  f.f4[0x18] = 0;
  f.f4[0x19] = 2;
  f.f4[0x1a] = 0;
  f.f4[0x1b] = 2;
  f.f4[0x1c] = 1;
  f.f4[0x1d] = 1;
  f.f4[0x1e] = 1;
  f.f4[0x1f] = 0;
  f.f4[0x20] = 1;
  f.f4[0x21] = 1;
  f.f4[0x22] = 0;
  f.f4[0x23] = 2;
  f.f4[0x24] = 2;
  f.f4[0x25] = 0;
  f.f4[0x26] = 0;
  f.f4[0x27] = 1;
  f.f4[0x28] = 1;
  f.f4[0x29] = 1;
  f.f4[0x2a] = 0;
  f.f4[0x2b] = 1;
  f.f4[0x2c] = 2;
  f.f4[0x2d] = 1;
  f.f4[0x2e] = 2;
  f.f4[0x2f] = 2;
  _asm lea edi, [ebp - 0xc0]
  _asm xor eax, eax
  _asm mov ecx, 7
  _asm rep stosd
  _asm stosw
  f.t54[0] = 0xd;
  f.t54[1] = 6;
  f.t54[2] = 4;
  f.t54[3] = 9;
  f.t54[4] = 2;
  f.t54[5] = 6;
  f.t54[6] = 5;
  f.t54[7] = 0x13;
  f.t54[8] = 7;
  f.t54[9] = 0xd;
  f.t54[10] = 6;
  f.t54[0xb] = 0xd;
  f.t54[0xc] = 0;
  f.t54[0xd] = 0xd;
  f.t54[0xe] = 9;
  f.t54[0xf] = 9;
  f.t54[0x10] = 6;
  f.t54[0x11] = 6;
  f.t54[0x12] = 0;
  f.t54[0x13] = 6;
  f.t54[0x14] = 0xd;
  f.t54[0x15] = 0xd;
  f.t54[0x16] = 9;
  f.t54[0x17] = 0x11;
  f.t54[0x18] = 0x11;
  f.t54[0x19] = 0x13;
  f.t54[0x1a] = 0xb;
  f.t54[0x1b] = 6;
  f.t54[0x1c] = 6;
  f.t54[0x1d] = 0;
  f.t54[0x1e] = 0xd;
  f.t54[0x1f] = 9;
  f.t54[0x20] = 2;
  f.t54[0x21] = 0x13;
  f.t54[0x22] = 0x12;
  f.t54[0x23] = 4;
  f.t54[0x24] = 6;
  f.t54[0x25] = 9;
  f.t54[0x26] = 6;
  f.t54[0x27] = 4;
  f.t54[0x28] = 0;
  f.t54[0x29] = 6;
  f.t54[0x2a] = 9;
  f.t54[0x2b] = 9;
  f.t54[0x2c] = 0x16;
  f.t54[0x2d] = 6;
  f.t54[0x2e] = 6;
  f.t54[0x2f] = 9;
  _asm lea edi, [ebp - 0x20]
  _asm xor eax, eax
  _asm mov ecx, 7
  _asm rep stosd
  _asm stosw
  for (f.counter = 0; f.counter < 0x30; f.counter = f.counter + 1) {
    (&DAT_006adb22)[f.counter * 0xae] = f.f4[f.counter];
    (&DAT_006adb21)[f.counter * 0xae] = f.a4[f.counter];
    (&DAT_006adb89)[f.counter * 0xae] = f.t54[f.counter];
  }
}
