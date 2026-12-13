// MATCH: exact
// Oracle function at virtual address 0x0043fad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#include <windows.h>
#undef atol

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

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb4c;
extern unsigned char DAT_006dd500;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_00715090;
int FUN_0043e580(void);
int FUN_0046f700(int param_1,int param_2);
int atol();

void FUN_0043fad0(void)

{
  struct {
    int local_c;
    long lVar1;
  } s;
  
  s.local_c = 0;
  if (DAT_00715090 == -1) {
    FUN_0046f700(2,4);
  }
  else if (DAT_00715090 == 0) {
    for (; s.local_c < 3; s.local_c = s.local_c + 1) {
      s.lVar1 = atol(&DAT_006dd500 + (s.local_c + 2) * 50);
      switch (s.local_c) {
      case 0:
        *(long *)(&DAT_006adb24 + DAT_0069c998 * 0xae) = s.lVar1;
        *(undefined4 *)(&DAT_006adb4c + DAT_0069c998 * 0xae) =
             *(undefined4 *)(&DAT_006adb24 + DAT_0069c998 * 0xae);
        *(undefined4 *)(DAT_00713cf0 + 0x2c) = *(undefined4 *)(&DAT_006adb4c + DAT_0069c998 * 0xae);
        *(undefined4 *)(DAT_00713cf0 + 4) = *(undefined4 *)(&DAT_006adb24 + DAT_0069c998 * 0xae);
        break;
      case 1:
        *(long *)(&DAT_006adb38 + DAT_0069c998 * 0xae) = s.lVar1;
        *(long *)(DAT_00713cf0 + 0x18) = s.lVar1;
        break;
      case 2:
        *(long *)(&DAT_006adb3c + DAT_0069c998 * 0xae) = s.lVar1;
        *(long *)(DAT_00713cf0 + 0x1c) = s.lVar1;
        break;
      }
    }
  }
  if ((DAT_00715090 == 0) || (DAT_00715090 == 1)) {
    FUN_0043e580();
  }
}
