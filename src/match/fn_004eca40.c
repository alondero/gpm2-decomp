// MATCH: exact
// Oracle function at virtual address 0x004eca40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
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

extern unsigned char DAT_005b0ab0;
extern unsigned char DAT_005b0bd0;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f61c;
undefined4 FUN_00511610(uint *param_1,uint *param_2);
int qsort();

void FUN_004eca40(void)

{
  struct {
    byte table[80];
    int pad;
    int local_c;
    int local_8;
  } s;
  
  s.local_8 = 0;
  DAT_0069c994 = 0;
  for (s.local_c = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
    if ((&DAT_0069eb3b)[s.local_c * 0xe78] != '\x02') {
      s.table[DAT_0069c994 * 6 + 4] = (byte)s.local_c;
      *(uint *)(s.table + DAT_0069c994 * 6) =
           0xffffff - (uint)*(ushort *)(&DAT_0069f61c + s.local_c * 0xe78);
      DAT_0069c994 = DAT_0069c994 + 1;
    }
  }
  qsort(s.table,DAT_0069c994,6,FUN_00511610);
  for (s.local_c = 0; s.local_c < ((int)DAT_0069c994 + 0); s.local_c = s.local_c + 1) {
    *(undefined1 **)(&DAT_005b0bd0 + s.local_c * 4) =
         &DAT_0069eb30 + (uint)s.table[s.local_c * 6 + 4] * 0xe78;
    (&DAT_005b0ab0)[s.local_c] = s.table[s.local_c * 6 + 4];
  }
}
