// MATCH: exact
// Oracle function at virtual address 0x00443160. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb58;
extern unsigned char DAT_0069eb59;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b6604;
extern unsigned char DAT_007168d8;
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);

uint FUN_00443160(int param_1,uint param_2)

{
  struct {
    uint result;
    int sum;
    int loop;
    int second;
    int first;
  } f;

  f.result = 50000;
  f.sum = 0;
  f.first = FUN_004416b0(param_1);
  f.second = FUN_00441710(param_1);
  for (f.loop = 0; f.loop < 5; f.loop = f.loop + 1) {
    f.sum = f.sum +
            ((int)*(short *)(&DAT_006ad16c + f.second * 0x4c + f.loop * 2) +
             (int)*(short *)(&DAT_006ac4fc + f.first * 0x4c + f.loop * 2));
  }
  f.result = f.result + f.sum * 500;
  if ((uint)(byte)(&DAT_0069eb58)[param_1 * 0xe78] != param_2) {
    f.result = f.result +
               (uint)(*(int *)(&DAT_007168d8 +
                              (uint)(byte)(&DAT_0069eb59)[param_1 * 0xe78] * 4 +
                              *(short *)(&DAT_006b6604 + param_2 * 0x94) * 0x54) * f.sum) / 100;
  }
  else {
    f.result = f.result / 10;
  }
  return f.result;
}
