// MATCH: exact
// Oracle function at virtual address 0x004abad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define ZEXT24(x) ((unsigned int)(short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_00638ba8;
extern unsigned char DAT_006adb20;
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int rand();

void FUN_004abad0(void)

{
  struct frame {
    int valid;
    int other_count;
    int table_count;
    int index;
    int active_count;
    int table [39];
  } f;

  f.active_count = 0;
  f.table_count = 0;
  f.other_count = 0;
  for (f.index = 0; f.index < 0x27; f.index++) {
    if ((*(byte *)(f.index * 0x606 + 0x514 + DAT_00638ba8) == '') ||
       (*(byte *)(f.index * 0x606 + 0x514 + DAT_00638ba8) == '')) {
      f.valid = 1;
    }
    else {
      f.valid = 0;
    }
    if (f.valid == 0) {
      goto scan_bottom;
    }
    f.active_count++;
    if (*(short *)(f.index * 0x606 + 6 + DAT_00638ba8) == 0x82) {
      f.table[f.table_count] =
           (int)(char)(&DAT_006adb20)[*(short *)(f.index * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
      f.table_count++;
    }
    else {
      f.other_count++;
    }
scan_bottom:
    ;
  }
  if (1 < f.table_count) {
    if (7 < f.table_count) {
      if ((rand() * 3) / 0x7fff == 0) {
        f.index = (rand() * 3) / 0x7fff;
        FUN_004b4010(0x42,0,3,f.table[f.index],f.table[f.index + 1],f.table[f.index + 2],0);
      }
      else {
        FUN_004b4010(0x42,0,2,f.other_count,0,0,0);
      }
    }
    else {
      FUN_004b4010(0x42,0,1,f.table_count,0,0,0);
    }
  }
}
