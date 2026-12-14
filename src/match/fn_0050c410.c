// MATCH: exact
// Oracle function at virtual address 0x0050c410. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069eb3b;
undefined4 FUN_00487130(void);
int FUN_0050c5f0(void);
int FUN_0050ca80(int param_1,int param_2,int param_3);

void FUN_0050c410(void)

{
  struct {
    int local_14;
    int local_10;
    int local_c;
    int uVar1;
  } f;
  
  f.local_c = 0;
  if (DAT_0066dc37 == '') {
    FUN_0050c5f0();
  }
  else if (DAT_0066dc37 != '') {
    for (f.local_c = 0; f.local_c < (DAT_0066d26a+0); f.local_c = f.local_c + 1) {
      if ((*(byte *)(f.local_c * 0x606 + 0x514 + DAT_00638ba8) < 8) &&
         ((&DAT_0069eb3b)[*(short *)(f.local_c * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '')) {
        f.local_14 = 0;
        for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
          if ((*(byte *)(f.local_10 * 3 + f.local_c * 0x606 + 0x517 + DAT_00638ba8) != 0) &&
             (*(char *)(f.local_10 * 3 + f.local_c * 0x606 + 0x519 + DAT_00638ba8) < 'd')) {
            f.local_14 = f.local_14 + 1;
          }
        }
        if (f.local_14 < 4) {
          f.uVar1 = *(undefined1 *)(f.local_c * 0x606 + 0x511 + DAT_00638ba8);
          if ((FUN_00487130() != 6) && ((DAT_0066dc37 == '' || (DAT_0066dc37 == '')))) {
            FUN_0050ca80(f.local_c,9,1);
          }
          *(undefined1 *)(f.local_c * 0x606 + 0x511 + DAT_00638ba8) = f.uVar1;
        }
      }
    }
  }
}
