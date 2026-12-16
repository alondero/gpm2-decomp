// MATCH: exact
// Oracle function at virtual address 0x00407f50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef unsigned long SIZE_T;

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

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e86a0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
int FUN_004080c0(void);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);

undefined4 FUN_00407f50(void)

{
  struct frame {
    int caption;
    int title;
    int counter;
    int sizes[14];
  } f;
  
  f.counter = 0;
  f.sizes[0] = 0x47b80;
  f.sizes[1] = 0xce40;
  f.sizes[2] = 0xa4cc;
  f.sizes[3] = 0xf610;
  f.sizes[4] = 0x9790;
  f.sizes[5] = 64000;
  f.sizes[6] = 0x6780;
  f.sizes[7] = 0xd480;
  f.sizes[8] = 62000;
  f.sizes[9] = 62000;
  f.sizes[10] = 60000;
  f.sizes[0xb] = 62000;
  f.sizes[0xc] = 62000;
  f.sizes[0xd] = 0;
  for (; f.counter < 0xe; f.counter = f.counter + 1) {
    if (f.sizes[f.counter] != 0) {
      (&DAT_006e86a0)[f.counter] = GlobalAlloc(0,f.sizes[f.counter]);
      if ((&DAT_006e86a0)[f.counter] == 0) {
        while (0 < f.counter) {
          f.counter = f.counter + -1;
          GlobalFree((HGLOBAL)(&DAT_006e86a0)[f.counter]);
        }
        LoadStringA(DAT_006f7348,0x12f8,&DAT_006e8a00,0xff);
        f.title = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x12f7,&DAT_006dace0,0xff);
        f.caption = (int)&DAT_006dace0;
        FUN_0044d760(0,f.caption,f.title,0);
        return 0;
      }
    }
    else {
      (&DAT_006e86a0)[f.counter] = 0;
    }
  }
  FUN_004080c0();
  return 1;
}
