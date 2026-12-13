// MATCH: exact
// Oracle function at virtual address 0x0046efc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f978;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_0046efc0(unsigned int param_1,unsigned int param_2)

{
  struct {
    int counter;
    undefined1 data[8];
    int unused;
  } local_10;
  
  if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((&DAT_0069eb3b)[param_1 * 0xe78] == '\x01'))
  {
    local_10.data[0] = (undefined1)param_1;
    local_10.data[1] = (undefined1)param_2;
    for (local_10.counter = 0; local_10.counter < 6; local_10.counter = local_10.counter + 1) {
      local_10.data[local_10.counter + 2] = (&DAT_0069f978)[param_2 + local_10.counter * 3 + param_1 * 0xe78];
    }
    FUN_00506c40(0x77,0,param_1,0,&local_10.data[0],10);
  }
}
