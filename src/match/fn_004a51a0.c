// MATCH: exact
// Oracle function at virtual address 0x004a51a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645fe4;
extern unsigned char DAT_006514e0;
extern unsigned char DAT_006514e2;
extern unsigned char DAT_006514e4;
extern unsigned char DAT_006514e6;
extern unsigned char DAT_006514e8;
extern unsigned char DAT_006514ea;
extern unsigned char DAT_006514ec;
extern unsigned char DAT_0066e4e0;
int FUN_0041de80(undefined4 param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);

void FUN_004a51a0(void)

{
  struct {
    int row;
    int car;
  } f;

  for (f.row = 0; f.row < 0xd; f.row = f.row + 1) {
    *(short *)(&DAT_006514e0 + f.row * 0xe) = FUN_0041de80(f.row,4) + 1;
    *(short *)(&DAT_006514e2 + f.row * 0xe) = FUN_0041de80(f.row,5) + 1;
    *(short *)(&DAT_006514e4 + f.row * 0xe) = FUN_0041de80(f.row,6) + 1;
    if (FUN_004417d0(f.row,2) != 0) {
      *(undefined2 *)(&DAT_006514e6 + f.row * 0xe) = 3;
    }
    else {
      *(undefined2 *)(&DAT_006514e6 + f.row * 0xe) = 2;
    }
    *(undefined2 *)(&DAT_006514e8 + f.row * 0xe) = 3;
    *(undefined2 *)(&DAT_006514ea + f.row * 0xe) = 100;
    *(undefined2 *)(&DAT_006514ec + f.row * 0xe) = 4;
  }
  if (DAT_0057b2ee != 0) {
    DAT_00645fe4 = 0;
    for (f.car = 0; f.car < 0x27; f.car = f.car + 1) {
      *(short *)(f.car * 0x606 + 0x74 + DAT_00638ba8) =
           *(short *)(f.car * 0x606 + 0x74 + DAT_00638ba8) | 0x200;
    }
  }
  else {
    DAT_00645fe4 = 1;
  }
  for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
    (&DAT_0066e4e0)[f.row] = 0xff;
  }
}
