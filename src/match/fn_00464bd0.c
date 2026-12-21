// MATCH: partial (masked 89.8%, 11 differ)
// Oracle function at virtual address 0x00464bd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern int DAT_0057b2ee;
extern unsigned char DAT_0069f03d;
extern unsigned char DAT_0069f16c;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_00464bd0(int param_1,undefined1 param_2,int param_3,undefined1 param_4)

{
  struct {
    char local_16;
    undefined1 local_17;
    undefined1 local_18;
    int local_1c;
  } s;
  undefined1 local_15 [17];
  
  if (DAT_0057b2ee == 0) {
  }
  else {
    s.local_18 = param_4;
    if (param_3 >= 0x13) {
      s.local_17 = param_2;
      s.local_16 = (char)-0x13 + param_3;
      local_15[0] = (&DAT_0069f03d)[param_1 * param_3 + 0xe78];
      FUN_00506c40(0x65,0,0xfe,0,&s.local_18,4);
    }
    else {
      s.local_17 = param_2;
      s.local_16 = (char)param_3;
      for (s.local_1c = 0; s.local_1c < 0x10; s.local_1c = s.local_1c + 1) {
        local_15[s.local_1c] = (&DAT_0069f16c)[param_3 * 0x10 + param_1 * 0xe78 + s.local_1c];
      }
      FUN_00506c40(0x66,0,0xfe,0,&s.local_18,0x13);
    }
  }
}
