// MATCH: exact
// Oracle function at virtual address 0x004aae80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern int DAT_00638ba8;
extern short DAT_006b1ca0;
extern short DAT_006b1ca8;
extern short DAT_006b1caa;
extern short DAT_006b1cac;
extern char DAT_006b1cb0;
extern short DAT_006b1fac;
undefined4 * FUN_004aad90(undefined4 *param_1);
undefined4 FUN_004c32f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);

void FUN_004aae80(void)

{
  struct {
    byte ec[28];
    int d0;
    int cc;
    int arr[39];
    undefined4 a2c[2];
    short s24;
    short s22;
    short s20;
    byte pad[12];
    int local_10;
    int local_c;
    int local_8;
  } f;
  
  *(_copy_26 *)(f.a2c) = *(_copy_26 *)((undefined4 *)FUN_004aad90(f.ec));
  f.local_10 = (int)DAT_006b1fac;
  f.local_8 = 0;
  for (f.d0 = 0; 0 + (int)DAT_006b1fac > f.d0; f.d0++) {
    if (FUN_004c32f0(0,(int)(short)(&DAT_006b1ca8)[f.d0 * 0xd],
                     (int)(short)(&DAT_006b1caa)[f.d0 * 0xd],
                     (int)(short)(&DAT_006b1cac)[f.d0 * 0xd],0,(int)f.s24,(int)f.s22,
                     (int)f.s20) != 0) {
      f.local_8++;
    }
  }
  if (3 < f.local_8) {
    for (f.d0 = 0; f.d0 < f.local_8; f.d0++) {
      f.arr[f.d0 + 3] = f.local_10 - (f.local_8 - f.d0);
    }
    f.arr[0] = f.local_10 - 3;
    f.arr[1] = f.local_10 - 2;
    f.arr[2] = f.local_10 - 1;
  }
  else {
    for (f.d0 = 0; f.d0 < f.local_8; f.d0++) {
      f.arr[f.d0] = f.local_10 - (f.local_8 - f.d0);
    }
  }
  for (f.cc = 0; f.cc + 0 < f.local_8; f.cc++) {
    f.d0 = f.arr[f.cc];
    f.local_c = (int)(short)(&DAT_006b1ca0)[f.d0 * 0xd];
    if (f.cc < 3) {
      (DAT_006b1fac)--;
      *(undefined2 *)(&DAT_006b1cb0 + f.d0 * 0x1a) = 0;
      *(char *)(f.local_c * 0x606 + 0x514 + DAT_00638ba8) =
           *(byte *)(f.local_c * 0x606 + 0x514 + DAT_00638ba8) + '\x14';
    }
  }
}
