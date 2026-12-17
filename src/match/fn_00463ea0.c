// MATCH: exact
// Oracle function at virtual address 0x00463ea0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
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

extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f624;
int rand();

undefined4 FUN_00463ea0(int param_1)

{
  struct {
    int group;
    uint a[31];
  } f;

  f.a[1] = 10;
  f.a[2] = 0x14;
  f.a[3] = 0x1e;
  f.a[4] = 0x28;
  f.a[5] = 0x32;
  f.a[6] = 0x14;
  f.a[7] = 0x1e;
  f.a[8] = 0x28;
  f.a[9] = 0x32;
  f.a[10] = 0x3c;
  f.a[11] = 0x1e;
  f.a[0xc] = 0x28;
  f.a[0xd] = 0x32;
  f.a[0xe] = 0x3c;
  f.a[0xf] = 0x46;
  f.a[0x10] = 0x28;
  f.a[0x11] = 0x32;
  f.a[0x12] = 0x3c;
  f.a[0x13] = 0x46;
  f.a[0x14] = 0x50;
  f.a[0x15] = 0x32;
  f.a[0x16] = 0x3c;
  f.a[0x17] = 0x46;
  f.a[0x18] = 0x50;
  f.a[0x19] = 0x5a;
  f.a[0x1a] = 0x3c;
  f.a[0x1b] = 0x46;
  f.a[0x1c] = 0x50;
  f.a[0x1d] = 0x5a;
  f.a[0x1e] = 100;
  f.group = (uint)(&DAT_0069eb50)[param_1 * 0xe78];
  f.a[0] = (uint)*(ushort *)(&DAT_0069f624 + param_1 * 0xe78);
  if (f.a[0] == 0) {
    return 0;
  }
  if (5 < (int)f.a[0]) {
    f.a[0] = 5;
  }
  _asm mov ebx, dword ptr [ebp - 0x7c]
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea ebx, [eax + ebx*4 - 4]
  _asm call rand
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp dword ptr [ebp + ebx - 0x78], eax
  _asm jle zero_path
  _asm mov eax, 1
  _asm jmp function_done
  _asm jmp function_done
zero_path:
  _asm xor eax, eax
  _asm jmp function_done
function_done:
  ;
}
