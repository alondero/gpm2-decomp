// MATCH: exact
// Oracle function at virtual address 0x004253d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_006b7430;
extern int DAT_006b7434;
extern char DAT_006b7438;
int FUN_00407da0(undefined4 param_1,int param_2,undefined4 param_3,int param_4,undefined4 param_5);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_004253d0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                 int param_7)

{
  struct {
    int iVar2;
    int local_c;
    int iVar1;
  } s;
  
  s.iVar1 = param_3 + param_1 - 2;
  s.iVar2 = param_3 + -5;
  if (*(int *)(&DAT_006b7438 + param_6 * 4) != 0) {
    s.local_c = ((param_5 - (&DAT_006b7430)[param_6]) * s.iVar2) / *(int *)(&DAT_006b7438 + param_6 * 4)
    ;
    _asm mov eax, dword ptr [ebp - 8]
    _asm mov ecx, dword ptr [ebp - 0xc]
    _asm cmp eax, ecx
    _asm jl clamped_min
    _asm mov eax, ecx
clamped_min:
    _asm test eax, eax
    _asm jg clamped_max
    _asm xor eax, eax
clamped_max:
    _asm mov dword ptr [ebp - 8], eax
  }
  else {
    if (param_5 >= (int)(&DAT_006b7434)[param_6]) {
      s.local_c = s.iVar2;
    }
    else {
      s.local_c = 0;
    }
  }
  FUN_0049d850(param_1,param_2,param_3,param_4);
  if (param_7 != 0) {
    FUN_00407da0(s.iVar1 - s.local_c,param_2 + 2,s.iVar1 + 1,param_4 + param_2 + -2,0xe0);
    FUN_00407de0(s.iVar1 - s.local_c,param_2 + 1,s.iVar1 + 1,param_4 + param_2 + -1,10,10,0);
  }
}
