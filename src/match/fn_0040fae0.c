// MATCH: exact
// Oracle function at virtual address 0x0040fae0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned short DAT_00645ddc;
extern unsigned int DAT_006dd4f4;
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0040fae0(undefined4 param_1,int param_2)

{
  struct {
    int counter;
    int dead_pointer;
    byte table[256];
    byte *font;
  } f;

  f.dead_pointer = (int)f.table;
  f.font = (byte *)DAT_006dd4f4;
  FUN_00403340(param_1,f.table,0x100);
  _asm mov dword ptr [ebp - 0x10c], 0
  _asm jmp font_loop_test
font_loop_increment:
  _asm inc dword ptr [ebp - 0x10c]
font_loop_test:
  _asm cmp dword ptr [ebp - 0x10c], 0x47b80
  _asm jge font_loop_done
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xffff00ff
  _asm mov word ptr DAT_00645ddc, ax
  _asm movsx eax, word ptr DAT_00645ddc
  _asm mov al, byte ptr [ebp + eax - 0x104]
  _asm and eax, 0xffff00ff
  _asm mov word ptr DAT_00645ddc, ax
  _asm mov al, byte ptr DAT_00645ddc
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov byte ptr [ecx], al
  _asm inc dword ptr [ebp - 4]
  _asm jmp font_loop_increment
font_loop_done:
  if (param_2 != 0) {
    FUN_0044d6a0(0,0,0x280,0x1cc);
  }
}
