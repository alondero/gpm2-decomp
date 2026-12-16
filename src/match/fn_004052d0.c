// MATCH: exact
// Oracle function at virtual address 0x004052d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006dfb08;

void FUN_004052d0(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  struct frame {
    int local_18;
    undefined1 *local_14;
    int cache_x;
    int cache_y;
    int local_8;
  } f;

  f.local_14 = (undefined1 *)DAT_006dd4f4;
  f.cache_x = param_1;
  f.cache_y = param_2;
  DAT_006dfb08 = param_5;
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm cmp dword ptr [ebp + 0x14], eax
  _asm jne vertical_case
  if (param_3 < param_1) {
    f.local_18 = param_1;
    param_1 = param_3;
    param_3 = f.local_18;
  }
  f.local_8 = param_3 - param_1;
  f.local_14 += f.cache_y * 0x280 + f.cache_x;
  f.local_18 = 0;
  do {
    if (f.local_18 < 2) {
      *f.local_14 = (undefined1)DAT_006dfb08;
    }
    f.local_14 = f.local_14 + 1;
    f.local_8 = f.local_8 + -1;
    f.local_18 = f.local_18 + 1;
    if (f.local_18 >= 4) {
      f.local_18 = 0;
    }
  } while (0 < f.local_8);
  goto function_end;
vertical_case:
  _asm mov eax, dword ptr [ebp + 8]
  _asm cmp dword ptr [ebp + 0x10], eax
  _asm jne function_end
  if (param_4 < param_2) {
    f.local_18 = param_2;
    param_2 = param_4;
    param_4 = f.local_18;
  }
  f.local_8 = param_4 - param_2;
  f.local_14 += f.cache_y * 0x280 + f.cache_x;
  f.local_18 = 0;
  do {
    if (f.local_18 < 2) {
      *f.local_14 = (undefined1)DAT_006dfb08;
    }
    f.local_14 = f.local_14 + 0x280;
    f.local_8 = f.local_8 + -1;
    f.local_18 = f.local_18 + 1;
    if (f.local_18 >= 4) {
      f.local_18 = 0;
    }
  } while (0 < f.local_8);
  goto function_end;
function_end:
  ;
}
