// MATCH: exact
// Oracle function at virtual address 0x005122f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef qsort
#undef sprintf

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

extern int DAT_00638ba8;
extern short DAT_0066d26a;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0071bf00;
int FUN_00406de0();
undefined * FUN_004087b0(int param_1);
undefined4 FUN_00511610();
int FUN_00527180(int param_1);
int qsort();
int sprintf();

void FUN_005122f0(void)

{
  struct frame {
    int index;
    unsigned char records [236];
    int y;
    int count;
    int x;
    char text [8];
    int row;
  } f;

  f.index = 0;
  f.count = 0;
  f.y = 0x24;
  f.x = 0x17;
  for (; f.index < DAT_0066d26a; f.index = f.index + 1) {
    if ((*(byte *)(f.index * 0x606 + 0x514 + DAT_00638ba8) < 8) && (f.index >= 0)) {
      *(undefined4 *)(f.records + f.count * 6) = FUN_00527180(f.index);
      f.records[f.count * 6 + 4] = (byte)f.index;
      f.count = f.count + 1;
    }
  }
  qsort(f.records,f.count,6,(void *)FUN_00511610);
  for (f.row = 0; f.row < f.count; f.row = f.row + 1) {
    f.index = (uint)f.records[f.row * 6 + 4];
    sprintf(f.text,&DAT_0071bf00,FUN_00527180(f.index));
    FUN_00406de0(f.text,f.x,f.y,0,0xb);
    FUN_00406de0(FUN_004087b0((int)*(short *)(f.index * 0x606 + 0x22 + DAT_00638ba8)),f.x + 0x19,
                 f.y,0,0xdc);
    FUN_00406de0(&DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)
                             [*(short *)(f.index * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
                 f.x + 0x8c,f.y,0,0xb);
    f.y = f.y + 0x10;
    if (f.y >= 0x119) {
      f.x = 0xf0;
      f.y = 0x24;
    }
  }
}
