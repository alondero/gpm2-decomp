// MATCH: exact
// Oracle function at virtual address 0x0051fc00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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

extern unsigned char DAT_0066d19c;
extern unsigned char DAT_0066d19d;
extern unsigned short DAT_0066d19e;
extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3e2;
extern unsigned char DAT_0066d3e4;
extern unsigned char DAT_0066d3e6;
extern unsigned char DAT_0066d3e8;
extern char DAT_006adb8b;
extern unsigned char DAT_006ba645;
extern unsigned char DAT_0071c2e0;
int FUN_00407550(void);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_004b3530(int param_1);
int FUN_0051fe30(void);
int FUN_00520420(void);
int rand();

void FUN_0051fc00(void)

{
  struct frame {
    uint hour_carry;
    int loop;
    uint local_18;
    uint local_14;
    uint local_10;
    int local_c;
    uint local_8;
  } f;
  
  f.loop = 0;
  f.hour_carry = 0;
  DAT_006ba645 = 0;
  f.local_18 = (uint)DAT_0066d19c;
  f.local_8 = (uint)DAT_0066d19d;
  f.local_10 = (uint)DAT_0066d19e;
  for (; f.loop < 4; f.loop = f.loop + 1) {
    if (*(unsigned short *)(&DAT_0066d3e4 + f.loop * 10) == 9999) {
      f.local_10 = f.local_10 + (rand() * 2000) / 0x7fff;
      while ((int)f.local_10 >= 1000) {
        f.local_10 = f.local_10 - 1000;
        f.local_8 = f.local_8 + 1;
        if (f.local_8 == 0x3c) {
          f.local_8 = 0;
          f.local_18 = f.local_18 + 1;
          if (f.local_18 == 0x3c) {
            f.local_18 = 0;
            f.hour_carry = f.hour_carry + 1;
          }
        }
      }
      if ((rand() * 10) / 0x7fff == 0) {
        f.local_8 = f.local_8 - 1;
      }
      *(short *)(&DAT_0066d3e4 + f.loop * 10) = (short)f.local_18;
      *(short *)(&DAT_0066d3e6 + f.loop * 10) = (short)f.local_8;
      *(short *)(&DAT_0066d3e8 + f.loop * 10) = (short)f.local_10;
      f.local_14 = (uint)((rand() << 2) / 0x7fff == 0);
      f.local_c = FUN_004417d0((&DAT_0066d3e0)[f.loop * 10],f.local_14) - 1;
      if ((&DAT_006adb8b)[f.local_c * 0xae] != '\0') {
        f.local_c = FUN_004417d0((&DAT_0066d3e0)[f.loop * 10],1 - f.local_14) - 1;
      }
      (&DAT_0066d3e2)[f.loop * 10] = (undefined1)f.local_c;
    }
  }
  FUN_004b3530(0x22,0);
  FUN_0044e0e0((void *)FUN_0051fe30,(void *)FUN_00520420,(void *)FUN_00407550);
  FUN_0044e240(0,&DAT_0071c2e0,0x23a,0x199,2,0x400d,1,1,0);
  FUN_0044ead0(0);
}
