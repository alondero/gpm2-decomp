// MATCH: exact
// Oracle function at virtual address 0x00431000. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069d252;
extern unsigned char DAT_0069f2a5;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb36;
extern unsigned char DAT_006b3d42;

void FUN_00431000(void)

{
  struct {
    int row;
    int value;
  } f;
  
  for (f.row = 0; f.row < 0xe; f.row = f.row + 1) {
    f.value = (uint)(byte)(&DAT_0069f2a6)[f.row * 0xe78];
    if (f.value <= 2) {
      (&DAT_0069f2a5)[f.row * 0xe78] = 4;
    }
    else if (f.value <= 9) {
      (&DAT_0069f2a5)[f.row * 0xe78] = 3;
    }
    else {
      (&DAT_0069f2a5)[f.row * 0xe78] = 2;
    }
  }
  for (f.row = 0; f.row < 0x20; f.row = f.row + 1) {
    *(undefined2 *)(&DAT_006b3d42 + f.row * 0x4c) = 4;
    *(undefined2 *)(&DAT_006ac4f2 + f.row * 0x4c) = 4;
    *(undefined2 *)(&DAT_006ad162 + f.row * 0x4c) = 4;
    *(undefined2 *)(&DAT_0069d252 + f.row * 0x4e) = 4;
  }
  for (f.row = 0; f.row < 0x4e; f.row = f.row + 1) {
    f.value = (uint)(byte)(&DAT_0069f2a8)[(uint)(byte)(&DAT_006adb21)[f.row * 0xae] * 0xe78];
    if (f.value < 3) {
      (&DAT_006adb36)[f.row * 0xae] = 4;
    }
    else if (f.value < 7) {
      (&DAT_006adb36)[f.row * 0xae] = 3;
    }
    else {
      (&DAT_006adb36)[f.row * 0xae] = 2;
    }
  }
}
