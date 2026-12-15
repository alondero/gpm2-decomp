// MATCH: exact
// Oracle function at virtual address 0x0047e590. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069eccc;
extern char DAT_0069f2a4;
extern char DAT_006b2e40;
extern char DAT_006b2e42;
extern char DAT_006b2e46;
extern char DAT_00717ec8;
extern char DAT_007180f0;

uint FUN_0047e590(int param_1,int param_2,int param_3)

{
  struct {
    uint value;
    int zero;
    int weights[5];
    int dead;
    uint percent;
  } frame;
  
  frame.weights[0] = 0x2d;
  frame.weights[1] = 0x19;
  frame.weights[2] = 0xf;
  frame.weights[3] = 10;
  frame.weights[4] = 5;
  frame.zero = 0;
  frame.dead = 0;
  frame.value = (uint)(frame.weights[*(int *)(&DAT_007180f0 + param_3 * 4)] *
                   *(int *)(&DAT_006b2e46 + param_2 * 0x1a)) / 100;
  if (*(uint *)(&DAT_006b2e42 + param_2 * 0x1a) < frame.value) {
    frame.value = 0;
  }
  if (*(int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + param_2 * 0x1a) * 4) == 0) {
    frame.percent = 100;
  }
  else {
    frame.percent = ((uint)*(ushort *)(&DAT_0069eccc + param_2 * 2 + param_1 * 0xe78) * 100) /
                  *(uint *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + param_2 * 0x1a) * 4);
    frame.percent = frame.percent < 100 ? frame.percent : 100;
  }
  if (((byte)(&DAT_0069f2a4)[frame.zero * 0xe78] == '') && (frame.percent < 10)) {
    frame.percent = 10;
  }
  frame.value = (frame.value + 0) * frame.percent;
  frame.value = frame.value / 100;
  frame.value = frame.value + (param_2 / 10) * 1000;
  frame.value = frame.value / 1000;
  frame.value = frame.value * 1000;
  frame.value = *(uint *)(&DAT_006b2e42 + param_2 * 0x1a) < frame.value ?
                *(uint *)(&DAT_006b2e42 + param_2 * 0x1a) : frame.value;
  return frame.value;
}
