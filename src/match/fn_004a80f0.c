// MATCH: exact
// Oracle function at virtual address 0x004a80f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern char DAT_00647460;
extern unsigned char DAT_006b4780;
int FUN_005115b0(int param_1,int param_2,int param_3);
int rand();

void FUN_004a80f0(void)

{
#pragma pack(push, 1)
  struct {
    int flag;
    int counter;
    int random;
    char *row;
  } f;
#pragma pack(pop)

  
  for (f.counter = 0; f.counter < 0x27; f.counter = f.counter + 1) {
    if ((*(byte *)(f.counter * 0x606 + 0x514 + DAT_00638ba8) == 5) ||
       (*(byte *)(f.counter * 0x606 + 0x514 + DAT_00638ba8) == 0x19)) {
      f.flag = 1;
    }
    else {
      f.flag = 0;
    }
    if ((f.flag) && ((&DAT_00647460)[f.counter] != 0)) {
      f.row = (char *)&DAT_006b4780 +
            (uint)*(byte *)(f.counter * 0x606 + 0x26 + DAT_00638ba8) * 0x90 * 1 +
            *(short *)(f.counter * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0;
      switch((&DAT_00647460)[f.counter]) {
      case 4:
        do {
          f.random = (rand() * 0x13) / 0x7fff;
        } while (FUN_005115b0((int)*(short *)(f.counter * 0x606 + 0x24 + DAT_00638ba8),
                              *(undefined1 *)(f.counter * 0x606 + 0x26 + DAT_00638ba8),f.random) == 0);
        *(short *)(f.row + f.random * 2 + 0x2e) = 0;
        break;
      case 5:
        *(short *)(f.row + 0x34) = 0;
        break;
      case 7:
        *(short *)(f.row + 0x2e) = 0;
        break;
      case 8:
        *(short *)(f.row + 0x3c) = 0;
        break;
      case 9:
        *(short *)(f.row + 0x32) = 0;
        break;
      case 0xf:
        *(short *)(f.row + 0x36) = 0;
        break;
      }
    }
  }
}
