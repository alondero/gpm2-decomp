// MATCH: exact
// Oracle function at virtual address 0x004a9310. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00645fca;
extern char DAT_0066d3b6;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
undefined4 FUN_0051ef20(int param_1);
int FUN_005329d0(int param_1,int param_2,int param_3,uint param_4,uint param_5);

void FUN_004a9310(void)

{
  struct frame {
    int local_34;
    byte count;
    undefined1 values [39];
    undefined1 *ptr;
  } f;
  
  f.ptr = f.values;
  if ((((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0057b2ee == 99 || (DAT_0057b2ee == 1)))
      ) && (DAT_0066d40a == 0)) {
    f.count = 0;
    for (f.local_34 = 0; f.local_34 < 0x27; f.local_34 = f.local_34 + 1) {
      if (FUN_0051ef20(f.local_34) != 0) {
        *f.ptr = (undefined1)f.local_34;
        f.ptr = f.ptr + 1;
        f.count++;
      }
    }
    FUN_00506c40(0x61,0,0xfd,0,&f.count,(int)f.ptr - (int)&f.count);
  }
  if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
    FUN_005329d0(1,0,0x66,(int)DAT_0066d3b6,(int)DAT_00645fca);
  }
}
