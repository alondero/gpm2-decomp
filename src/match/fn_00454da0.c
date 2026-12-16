// MATCH: exact
// Oracle function at virtual address 0x00454da0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_006b2250;
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);

int FUN_00454da0(undefined4 param_1)

{
  struct frame {
    int helper;
    int counter;
    int sum;
    int save99c;
    int save998;
    int save994;
  } f;
  
  f.counter = 0;
  f.save994 = DAT_0069c994;
  f.save998 = DAT_0069c998;
  f.save99c = DAT_0069c99c;
  f.sum = 0;
  DAT_0069c994 = param_1;
  for (; f.counter <= 7; f.counter = f.counter + 1) {
    for (DAT_0069c998 = 0; DAT_0069c998 < 3; DAT_0069c998 = DAT_0069c998 + 1) {
      f.helper = FUN_00456dc0(DAT_0069c994,DAT_0069c998,f.counter,0,2);
      f.sum = f.sum + *(int *)(&DAT_006b2250 + (f.counter * 0x10 + f.helper) * 6);
    }
  }
  DAT_0069c994 = f.save994;
  DAT_0069c998 = f.save998;
  DAT_0069c99c = f.save99c;
  return f.sum;
}
