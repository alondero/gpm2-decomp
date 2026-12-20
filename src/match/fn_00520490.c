// MATCH: exact
// Oracle function at virtual address 0x00520490. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

void FUN_00520490(undefined4 param_1,int param_2)

{
#pragma pack(push, 1)
  struct {
    int bVar1;
    int local_80;
    int aiStack_7c [5];
    int aiStack_68 [5];
    int aiStack_54 [5];
    int aiStack_40 [5];
    int aiStack_2c [5];
    int aiStack_18 [5];
  } _f;
#pragma pack(pop)
  
  for (_f.local_80 = 0; _f.local_80 < 5; _f.local_80 = _f.local_80 + 1) {
    _f.aiStack_7c[_f.local_80] = 0;
    _f.aiStack_68[_f.local_80] = 0;
    _f.aiStack_54[_f.local_80] = 0;
    _f.aiStack_40[_f.local_80] = 0;
    _f.aiStack_2c[_f.local_80] = 0;
    _f.aiStack_18[_f.local_80] = 0;
  }
  for (_f.local_80 = 0; _f.local_80 < 0x118; _f.local_80 = _f.local_80 + 1) {
    if (('\0' < *(byte *)(_f.local_80 * 1 + param_2 * 0x606 + 0x19a + DAT_00638ba8)) &&
       ('\0' < *(byte *)(_f.local_80 * 1 + param_2 * 0x606 + 0x82 + DAT_00638ba8))) {
      _f.bVar1 = *(byte *)(_f.local_80 * 1 + param_2 * 0x606 + 0x3ca + DAT_00638ba8);
      _f.aiStack_7c[_f.bVar1] =
           _f.aiStack_7c[_f.bVar1] + (int)*(byte *)((char *)(param_2 * 0x606 + DAT_00638ba8 + 0x19a) + _f.local_80);
      _f.aiStack_54[_f.bVar1] = _f.aiStack_54[_f.bVar1] + 1;
      _f.bVar1 = *(byte *)(_f.local_80 * 1 + param_2 * 0x606 + 0x2b2 + DAT_00638ba8);
      _f.aiStack_68[_f.bVar1] =
           _f.aiStack_68[_f.bVar1] + (int)*(byte *)((char *)(param_2 * 0x606 + DAT_00638ba8 + 0x82) + _f.local_80);
      _f.aiStack_40[_f.bVar1] = _f.aiStack_40[_f.bVar1] + 1;
    }
  }
  for (_f.local_80 = 0; _f.local_80 < 5; _f.local_80 = _f.local_80 + 1) {
    if (0 < _f.aiStack_54[_f.local_80]) {
      _f.aiStack_2c[_f.local_80] = _f.aiStack_7c[_f.local_80] / _f.aiStack_54[_f.local_80];
    }
    if (0 < _f.aiStack_40[_f.local_80]) {
      _f.aiStack_18[_f.local_80] = _f.aiStack_68[_f.local_80] / _f.aiStack_40[_f.local_80];
    }
  }
  for (_f.local_80 = 0x109; _f.local_80 < 0x10e; _f.local_80 = _f.local_80 + 1) {
    *(undefined1 *)(_f.local_80 * 1 + param_2 * 0x606 + 0x2b2 + DAT_00638ba8) = _f.aiStack_18[_f.local_80 - 0x109];
    *(undefined1 *)(_f.local_80 * 1 + param_2 * 0x606 + 0x3ca + DAT_00638ba8) = _f.aiStack_2c[_f.local_80 - 0x109];
  }
}
