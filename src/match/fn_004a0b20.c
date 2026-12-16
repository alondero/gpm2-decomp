// MATCH: exact
// Oracle function at virtual address 0x004a0b20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_0066d26a;
extern short DAT_0066d3b4;

void FUN_004a0b20(int param_1,undefined2 *param_2)

{
  struct {
    int local_1c;
    int local_18;
    int local_14;
    int local_10;
    int local_c;
    int local_8;
  } s;
  
  if (DAT_0066d26a + -1 == param_1) {
    s.local_c = 0;
  }
  else {
    s.local_c = param_1 + 1;
  }
  if (param_1 == 0) {
    s.local_1c = DAT_0066d26a - 1;
  }
  else {
    s.local_1c = param_1 - 1;
  }
  s.local_18 = 0x7fff;
  s.local_8 = -0x7fff;
  for (s.local_10 = 0; s.local_10 < (&DAT_0066d26a)[0]; s.local_10 = s.local_10 + 1) {
    if (s.local_10 != param_1) {
      s.local_14 = (int)*(short *)(s.local_10 * 0x606 + 4 + DAT_00638ba8) -
                 (int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8);
      if (s.local_14 < 0) {
        s.local_14 = s.local_14 + DAT_0066d3b4;
      }
      _asm mov eax, dword ptr [ebp - 0x14]
      _asm cmp dword ptr [ebp - 0x10], eax
      _asm jge skip_min
      s.local_18 = s.local_14;
      s.local_c = s.local_10;
skip_min:
      ;
      _asm mov eax, dword ptr [ebp - 4]
      _asm cmp dword ptr [ebp - 0x10], eax
      _asm jle skip_max
      s.local_8 = s.local_14;
      s.local_1c = s.local_10;
skip_max:
      ;
    }
  }
  *param_2 = (short)s.local_c;
  param_2[1] = (short)s.local_1c;
}
