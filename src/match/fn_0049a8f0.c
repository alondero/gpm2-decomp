// MATCH: exact
// Oracle function at virtual address 0x0049a8f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

void FUN_0049a8f0(int param_1,int param_2)

{
  ushort *local_8;
  switch(param_2) {
  case 0:
    local_8 = (ushort *)(param_1 * 0x606 + DAT_00638ba8 + 0x594);
    break;
  case 1:
    local_8 = (ushort *)(param_1 * 0x606 + DAT_00638ba8 + 0x57c);
    break;
  case 2:
    local_8 = (ushort *)(param_1 * 0x606 + DAT_00638ba8 + 0x588);
    break;
  }
  *local_8 = (ushort)*(byte *)(param_1 * 0x606 - -0x21 + DAT_00638ba8);
  local_8[1] = *(ushort *)(param_1 * 0x606 - -0x4ea + DAT_00638ba8);
  local_8[2] = *(ushort *)(param_1 * 0x606 - -0x4ec + DAT_00638ba8);
  local_8[3] = *(ushort *)(param_1 * 0x606 - -0x4ee + DAT_00638ba8);
  local_8[4] = *(ushort *)(param_1 * 0x606 - -0x4f0 + DAT_00638ba8);
  *(undefined1 *)(param_1 * 0x606 - -0x5a0 + DAT_00638ba8) = (undefined1)param_2;
  *(undefined1 *)(param_1 * 0x606 - -0x5a0 + DAT_00638ba8) = 0;
}
