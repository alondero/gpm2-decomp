// MATCH: exact
// Oracle function at virtual address 0x004a0a20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_0066dc37;

int FUN_004a0a20(int param_1)

{
  struct {
    int valid;
    int index;
    int unused1;
    int unused2;
  } f;

  f.index = 0;
  f.unused1 = 0;
  f.unused2 = 0;
scan_loop:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, dword ptr [ebp + 8]
  _asm jne scan_increment
  if ((*(byte *)(f.index * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) ||
     ((uint)*(byte *)(f.index * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37 + 0x14)) {
    f.valid = 1;
  }
  else {
    f.valid = 0;
  }
  _asm cmp dword ptr [ebp - 0x10], 0
  _asm je scan_increment
  return f.index;
  _asm jmp scan_test
scan_increment:
  f.index = f.index + 1;
scan_test:
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jl scan_loop
  _asm cmp dword ptr [ebp - 0xc], 0x27
  _asm jl return_index
  return 0;
  goto function_end;
return_index:
  return f.index;
function_end:
  ;
}
