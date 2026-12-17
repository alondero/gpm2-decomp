// MATCH: exact
// Oracle function at virtual address 0x0045aa80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_006909e0;
extern int DAT_0069c99c;
extern char DAT_0069ced4;
extern char DAT_0069f16c;
extern char DAT_006b9560;
extern short DAT_006dc7e0;
extern int DAT_006f7344;
extern char DAT_007176c8;
extern char s_part_part_d_edy_00717988[];
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00409670(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();

void FUN_0045aa80(uint param_1)

{
  struct frame {
    int cache_100;
    undefined4 local_100;
    int iVar1;
    byte local_f8 [16];
    undefined4 local_e8;
    int local_e4;
    uint local_e0;
    byte local_dc [216];
  } f;
  
  f.local_dc[0] = 3;
  f.local_dc[1] = 3;
  f.local_dc[2] = 3;
  f.local_dc[3] = 3;
  f.local_dc[4] = 4;
  f.local_dc[5] = 4;
  f.local_dc[6] = 4;
  f.local_dc[7] = 4;
  f.local_dc[8] = 4;
  f.local_dc[9] = 4;
  f.local_dc[10] = 4;
  f.local_dc[0xb] = 4;
  f.local_dc[0xc] = 4;
  f.local_dc[0xd] = 4;
  f.local_dc[0xe] = 4;
  f.local_dc[0xf] = 4;
  f.local_f8[0] = 4;
  f.local_f8[1] = 4;
  f.local_f8[2] = 4;
  f.local_f8[3] = 4;
  f.local_f8[4] = 5;
  f.local_f8[5] = 5;
  f.local_f8[6] = 5;
  f.local_f8[7] = 5;
  f.local_f8[8] = 6;
  f.local_f8[9] = 6;
  f.local_f8[10] = 6;
  f.local_f8[0xb] = 6;
  f.local_f8[0xc] = 6;
  f.local_f8[0xd] = 6;
  f.local_f8[0xe] = 6;
  f.local_f8[0xf] = 6;
  f.cache_100 = DAT_006909e0;
  sprintf((char *)(f.local_dc + 0x10),s_part_part_d_edy_00717988,DAT_0069c99c);
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp + 8], 0x10
  _asm jl within_bounds
  _asm jmp function_end
within_bounds:
    FUN_00403460(f.local_dc + 0x10,DAT_006f7344,0x14a0,f.local_e0);
    if (DAT_006909e0 == param_1) {
      f.local_100 = 0xb;
      f.local_e8 = 0;
    }
    else {
      f.local_100 = 10;
      f.local_e8 = 0x700;
    }
    _asm mov eax, dword ptr [ebp + 8]
  _asm and eax, 0xfffffffc
  _asm sar eax, 0
  _asm mov ecx, eax
  _asm add eax, eax
  _asm sub eax, ecx
  _asm mov eax, dword ptr DAT_007176c8[eax]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov cl, byte ptr [ebp + ecx - 0xf4]
  _asm and ecx, 0xff
  _asm add eax, ecx
  _asm mov dword ptr [ebp - 0xf8], eax
    f.local_e4 = (uint)f.local_dc[param_1] + (param_1 & 3) * 0x45 + 0xb6;
    FUN_00409670(0,f.local_e4,f.iVar1,0x3c,0x2c,DAT_006f7344,f.local_e8);
    FUN_00407de0(f.local_e4,f.iVar1,f.local_e4 + 0x3c,f.iVar1 + 0x2c,f.local_100,f.local_100,0);
    if ((int)*(char *)((int)&DAT_0069ced4 + DAT_0069c99c) < (int)param_1) {
      FUN_004091c0(2,f.local_e4 + 0xf,f.iVar1 + 9,0x28,0x24,&DAT_006b9560);
    }
    FUN_0044d6a0(f.local_e4,f.iVar1,0x3d,0x2d);
function_end:
  ;
}
