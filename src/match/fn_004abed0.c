// MATCH: exact
// Oracle function at virtual address 0x004abed0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_00651480;
extern unsigned char DAT_0066dc37;

void FUN_004abed0(void)

{
  struct frame {
    int valid;
    int scores [39];
    int inner;
    int outer;
    int temp;
    int order [39];
  } f;
  
  for (f.outer = 0; f.outer < 0x27; f.outer = f.outer + 1) {
    f.order[f.outer] = f.outer;
    if ((*(byte *)(f.outer * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) ||
       ((uint)*(byte *)(f.outer * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37 + 0x14)) {
      f.valid = true;
    }
    else {
      f.valid = false;
    }
    if (!f.valid) {
      f.scores[f.outer] = -3;
    }
    else {
      f.scores[f.outer] = (int)*(short *)(f.outer * 0x606 + 4 + DAT_00638ba8);
    }
  }
  _asm mov dword ptr [ebp - 0xa4], 0
  _asm jmp outer_increment_test
outer_increment:
  _asm inc dword ptr [ebp - 0xa4]
outer_increment_test:
  _asm cmp dword ptr [ebp - 0xa4], 0x26
  _asm jge outer_done
  _asm mov dword ptr [ebp - 0xa8], 0
  _asm jmp inner_increment_test
inner_increment:
  _asm inc dword ptr [ebp - 0xa8]
inner_increment_test:
  _asm cmp dword ptr [ebp - 0xa8], 0x26
  _asm jge inner_done
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, dword ptr [ebp - 0xa8]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x144]
  _asm cmp dword ptr [ebp + eax*4 - 0x140], ecx
  _asm jle empty_else
  f.temp = f.scores[f.inner + 1];
  f.scores[f.inner + 1] = f.scores[f.inner];
  f.scores[f.inner] = f.temp;
  f.temp = f.order[f.inner + 1];
  f.order[f.inner + 1] = f.order[f.inner];
  f.order[f.inner] = f.temp;
  _asm jmp inner_increment
empty_else:
  _asm jmp inner_increment
inner_done:
  _asm jmp outer_increment
outer_done:
  ;
  for (f.outer = 0; f.outer < 0x1a; f.outer = f.outer + 1) {
    *(short *)(&DAT_00651480 + f.outer * 2) = (short)f.order[f.outer];
  }
}
