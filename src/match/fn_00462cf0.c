// MATCH: exact
// Oracle function at virtual address 0x00462cf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SUB42(x, n) ((short)((unsigned int)(x) >> ((n) * 8)))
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

extern char DAT_00692f9c;
extern char DAT_0069ee9c;
extern char DAT_006b3d28;
extern char DAT_0069eb30;
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern unsigned int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00450ad0(void);
int FUN_00453950(void);
int FUN_00462c10(int param_1);

void FUN_00462cf0(void)

{
  short *mm;
  int pp;
  int jj;
  
  mm = (short *)(&DAT_0069eb30 + DAT_006dc7e0 * 0xe78 + 0x36c);
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    FUN_00453950();
    break;
  case 2:
    if (0 < *mm) {
      (*mm)--;
      DAT_006b3d28 = 1;
    }
    FUN_00462c10(1);
    break;
  case 3:
    if (*mm < 100) {
      (*mm)++;
      DAT_006b3d28 = 1;
    }
    FUN_00462c10(1);
    break;
  case 4:
    pp = DAT_006be730 + -0x14;
    *mm = 100 - max(0,min(pp,100));
    DAT_006b3d28 = 1;
    FUN_00462c10(1);
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      jj = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      jj = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (jj >= 100) {
      FUN_00450ad0();
    }
    break;
  }
}
