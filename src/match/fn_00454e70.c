// MATCH: exact
// Oracle function at virtual address 0x00454e70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b2250;
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);

int FUN_00454e70(undefined4 param_1)

{
  struct {
    int call_result;
    int outer;
    int total;
    int saved_998;
    int saved_994;
  } s;

  s.outer = 0xb;
  s.saved_994 = DAT_0069c994;
  s.saved_998 = DAT_0069c998;
  s.total = 0;
  DAT_0069c994 = param_1;
  for (; s.outer < 0x13; s.outer = s.outer + 1) {
    for (DAT_0069c998 = 0; (int)DAT_0069c998 < 3; DAT_0069c998 = DAT_0069c998 + 1) {
      s.call_result = FUN_00456dc0(DAT_0069c994,DAT_0069c998,s.outer,0,2);
      s.total = s.total + *(int *)(&DAT_006b2250 + (s.outer * 0x10 + s.call_result) * 6);
    }
  }
  DAT_0069c994 = s.saved_994;
  DAT_0069c998 = s.saved_998;
  return s.total;
}
