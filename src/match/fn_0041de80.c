// MATCH: exact
// Oracle function at virtual address 0x0041de80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d260;
extern unsigned char DAT_0069d262;
extern unsigned char DAT_0069d264;
extern unsigned char DAT_0069d266;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac4fe;
extern unsigned char DAT_006ac500;
extern unsigned char DAT_006ac502;
extern unsigned char DAT_006ac504;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad16e;
extern unsigned char DAT_006ad170;
extern unsigned char DAT_006ad172;
extern unsigned char DAT_006ad174;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d4e;
extern unsigned char DAT_006b3d50;
extern unsigned char DAT_006b3d52;
extern unsigned char DAT_006b3d54;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

int FUN_0041de80(undefined4 param_1,int param_2)

{
  int iVar1;

  iVar1 = FUN_00441650(param_1);
  switch(param_2) {
  case 4:
    _asm mov eax, dword ptr [ebp - 4]
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*8]
    _asm lea eax, [ecx + eax*2]
    _asm movsx eax, word ptr DAT_006b3d4e[eax*4]
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006b3d50[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006b3d52[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006b3d54[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006b3d4c[ecx*4]
    _asm add eax, ecx
    goto done;
  case 5:
    iVar1 = FUN_004416b0(param_1);
    _asm mov eax, dword ptr [ebp - 4]
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*8]
    _asm lea eax, [ecx + eax*2]
    _asm movsx eax, word ptr DAT_006ac4fe[eax*4]
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ac500[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ac502[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ac504[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ac4fc[ecx*4]
    _asm add eax, ecx
    goto done;
  case 6:
    iVar1 = FUN_00441710(param_1);
    _asm mov eax, dword ptr [ebp - 4]
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*8]
    _asm lea eax, [ecx + eax*2]
    _asm movsx eax, word ptr DAT_006ad16e[eax*4]
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ad170[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ad172[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ad174[ecx*4]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*2]
    _asm movsx ecx, word ptr DAT_006ad16c[ecx*4]
    _asm add eax, ecx
    goto done;
  case 7:
    iVar1 = FUN_00441770(param_1);
    _asm mov eax, dword ptr [ebp - 4]
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm add eax, ecx
    _asm movsx eax, word ptr DAT_0069d260[eax + eax*2]
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm add ecx, edx
    _asm movsx ecx, word ptr DAT_0069d262[ecx + ecx*2]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm add ecx, edx
    _asm movsx ecx, word ptr DAT_0069d264[ecx + ecx*2]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm add ecx, edx
    _asm movsx ecx, word ptr DAT_0069d266[ecx + ecx*2]
    _asm add eax, ecx
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm add ecx, edx
    _asm movsx ecx, word ptr DAT_0069d25e[ecx + ecx*2]
    _asm add eax, ecx
    goto done;
  }
 done:
  ;
}
