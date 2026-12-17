// MATCH: exact
// Oracle function at virtual address 0x0044a4c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern unsigned int DAT_006e572c;
extern int DAT_0069743c;
extern int DAT_00716fd0;
extern unsigned char DAT_00716fc0;
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_0044a590(int param_1,int param_2);

void FUN_0044a4c0(void)

{
  struct frame {
    int unused_global;
    int ycopy;
    int row;
    int y;
    int x;
    int width;
    int unused_table;
  } f;
  
  f.row = 0;
  f.unused_table = (&DAT_00716fd0)[DAT_0069c990];
  f.x = (uint)DAT_0069c944;
  f.y = (uint)DAT_0069c946;
  f.width = DAT_006e572c - f.x;
  f.ycopy = f.y;
  f.unused_global = DAT_0069743c;
  for (; f.row < (int)(uint)(byte)(&DAT_00716fc0)[DAT_0069c990]; f.row = f.row + 1) {
    FUN_0044a590(f.row,0);
  }
  FUN_00407de0(f.x,f.ycopy,(f.width + f.x) - 2,
               (uint)(byte)(&DAT_00716fc0)[DAT_0069c990] * 0x10 + f.ycopy + 1,
               10,10,0);
}
