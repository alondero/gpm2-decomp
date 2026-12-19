// MATCH: exact
// Oracle function at virtual address 0x004de580. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define abs abs_hidden
#include <windows.h>
#undef abs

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

extern unsigned char DAT_005beb90;
extern unsigned char DAT_005c80e0;
int abs();

int FUN_004de580(int param_1,int param_2,int param_3,int param_4)

{
  struct {
    int local_c;
    int local_8;
  } s;
  
  s.local_8 = 0;
  if (param_4 == 1) {
    s.local_8 = *(short *)(&DAT_005c80e0 + param_1 * 2) + -1;
  }
  if ((s.local_8 + 0) == param_3) {
    return -1;
  }
  if (param_2 < 0) {
    param_2 = -param_2;
  }
  s.local_c = param_4 + param_3;
  if (param_4 == 1) {
    for (; (s.local_c + 0) <= s.local_8; s.local_c = s.local_c + 1) {
      if (abs((int)*(short *)(&DAT_005beb90 + s.local_c * 0x2a + param_1 * 0xb7c)) == param_2) {
        return s.local_c;
      }
      else {
      }
    }
  }
  else {
    for (; s.local_c >= 0; s.local_c = s.local_c + -1) {
      if (abs((int)*(short *)(&DAT_005beb90 + s.local_c * 0x2a + param_1 * 0xb7c)) == param_2) {
        return s.local_c;
      }
    }
  }
  return -1;
}
