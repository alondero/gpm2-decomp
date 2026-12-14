// MATCH: exact
// Oracle function at virtual address 0x004a1b80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (short)(b))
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

undefined4 FUN_004a1b80(int param_1,int param_2)

{
  struct {
    short result[2];
    int y;
    int x;
  } s;
  
  s.x = (int)*(short *)(param_1 * 0x606 + DAT_00638ba8);
  s.y = (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8);
  switch((int)*(short *)(param_1 * 0x606 + 10 + DAT_00638ba8)) {
  case 2:
  case 3:
    s.y = s.y - param_2;
  case 0:
  case 1:
    s.x = s.x - param_2;
    break;
  case 6:
  case 7:
    s.x = s.x + param_2;
  case 4:
  case 5:
    s.y = s.y - param_2;
    break;
  case 10:
  case 0xb:
    s.y = s.y + param_2;
  case 8:
  case 9:
    s.x = s.x + param_2;
    break;
  case 0xe:
  case 0xf:
    s.x = s.x - param_2;
  case 0xc:
  case 0xd:
    s.y = s.y + param_2;
    break;
  }
  if (s.x < 3) {
    s.x = 3;
  }
  if (s.y < 3) {
    s.y = 3;
  }
  if (s.x >= 0x27d) {
    s.x = 0x27c;
  }
  if (s.y >= 0x1b8) {
    s.y = 0x1b7;
  }
  s.result[0] = (short)s.x;
  s.result[1] = (short)s.y;
  return *(undefined4 *)s.result;
}
