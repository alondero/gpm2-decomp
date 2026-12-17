// MATCH: exact
// Oracle function at virtual address 0x00484bc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern unsigned int DAT_0058abe0;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00690a10;
extern unsigned int DAT_00695f00;
extern char DAT_006e8ef0;
extern unsigned char DAT_00718880;
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1,int param_2);
int FUN_00451620(int param_1,int param_2);
int FUN_00481250(void);
undefined4 FUN_0051ef20(int param_1);
int sprintf();

void FUN_00484bc0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int local_10;
  
  local_10 = 0;
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xb
  _asm jne control_row_exit
  _asm cmp dword ptr DAT_00695f00, offset FUN_00481250
  _asm jne control_row_exit
  _asm cmp dword ptr DAT_0058abe0, offset FUN_00481250
  _asm jne control_row_exit
  _asm jmp control_row_body
control_row_exit:
  _asm jmp control_row_epilogue
control_row_body:
    for (; local_10 < 4; local_10 = local_10 + 1) {
      iVar1 = FUN_0044ff50(local_10 + 0x37);
      uVar2 = FUN_0044ff50(local_10 + 0x50);
      _asm mov eax, dword ptr [ebp - 0xc]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 9
      _asm add ecx, edx
      _asm add ecx, edx
      _asm lea ecx, [ecx + ecx*2]
      _asm add eax, ecx
      _asm mov ecx, dword ptr DAT_00638ba8
      _asm mov al, byte ptr [eax + ecx + 0x5e]
      _asm and eax, 0xff
      _asm push eax
      _asm push offset DAT_00718880
      _asm mov eax, dword ptr [ebp - 8]
      _asm lea eax, [eax + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm lea eax, DAT_00690a10[eax*2]
      _asm push eax
      _asm call sprintf
      _asm add esp, 0xc
      if ((FUN_0051ef20(param_1) == 0) || (8 <= (int)(uint)*(byte *)(param_1 * 0x606 + 0x514 + DAT_00638ba8))) {
        FUN_00450010(uVar2);
        FUN_00450010(iVar1);
        FUN_00451620(iVar1,0);
      }
      else {
        _asm mov eax, dword ptr [ebp - 0xc]
        _asm mov ecx, dword ptr [ebp + 8]
        _asm mov edx, ecx
        _asm shl ecx, 9
        _asm add ecx, edx
        _asm add ecx, edx
        _asm lea ecx, [ecx + ecx*2]
        _asm add eax, ecx
        _asm mov ecx, dword ptr DAT_00638ba8
        _asm mov al, byte ptr [eax + ecx + 0x5e]
        _asm and eax, 0xff
        _asm cmp eax, 0xff
        _asm jne control_row_final
        FUN_00450270(uVar2,0);
        FUN_00450010(iVar1);
        FUN_00451620(iVar1,0);
        _asm jmp control_row_done
control_row_final:
        FUN_00450010(uVar2);
        FUN_00450270(iVar1,0);
        FUN_0044eb90(iVar1,4);
control_row_done:
        ;
      }
    }
control_row_epilogue:
  ;
}
