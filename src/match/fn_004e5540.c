// MATCH: exact
// Oracle function at virtual address 0x004e5540. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define qsort qsort_hidden
#include <windows.h>
#undef memmove
#undef qsort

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

extern char DAT_005be7c0;
extern char DAT_005beb44;
extern short DAT_005beb80;
extern char s_records_dat_0071abd4[];
undefined4 FUN_00403510(LPCSTR param_1,LPCCH param_2,UINT param_3);
undefined4 FUN_004e5610();
int memmove();
int qsort();

void FUN_004e5540(int param_1)

{
  int index;

  if ((int)(&DAT_005be7c0 + 0) + 0x384 != param_1) {
    memmove((int)(&DAT_005be7c0 + 0) + 0x384,param_1,0x3c);
  }
  qsort(&DAT_005be7c0,0x10,0x3c,FUN_004e5610);
  param_1 = (int)&DAT_005be7c0;
  for (index = 0; index < 0xf; index = index + 1) {
    if ((uint)(byte)*(char *)(param_1 + 0x3a) != 0) {
      *(char *)(param_1 + 0x3a) = 0;
      if ((int)DAT_005beb80 < 0xf) {
        ++DAT_005beb80;
      }
    }
    else {
      param_1 = param_1 + 0x3c;
    }
  }
  FUN_00403510(s_records_dat_0071abd4,&DAT_005be7c0,0x3c2);
}
