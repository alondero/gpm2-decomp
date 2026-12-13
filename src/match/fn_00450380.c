// MATCH: exact
// Oracle function at virtual address 0x00450380. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define tolower tolower_hidden
#include <windows.h>
#undef strcpy
#undef tolower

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

extern unsigned char DAT_00690a10;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned char DAT_00692f84;
extern unsigned char DAT_00692f88;
extern unsigned char DAT_00692f8c;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
extern unsigned char DAT_00692fa0;
extern unsigned char DAT_00692fa4;
extern unsigned char DAT_00692fa8;
extern unsigned char DAT_00692fac;
int FUN_00404210(undefined1 param_1);
int strcpy();
int tolower();

void FUN_00450380(int param_1,char *param_2,uint param_3,int param_4,int param_5,undefined4 param_6)

{
  struct {
    int width;
    int total;
    char *cursor;
  } local;

  local.total = 0;
  local.width = *(int *)(&DAT_00692f7c + param_1 * 0x40) - *(int *)(&DAT_00692f74 + param_1 * 0x40);
  local.cursor = param_2;
  *(undefined4 *)(&DAT_00692fac + param_1 * 0x40) = param_6;
  if (((param_3 != 0) && (param_4 != 0)) && ((param_3 & 0x4000) == 0)) {
    param_3 = tolower((int)param_2[param_4 + -1]);
  }
  *(uint *)(&DAT_00692f88 + param_1 * 0x40) = param_3;
  *(undefined4 *)(&DAT_00692fa0 + param_1 * 0x40) = 0;
  *(undefined4 *)(&DAT_00692fa4 + param_1 * 0x40) = 0;
  if (local.cursor != (char *)0x0) {
    while (*local.cursor != '\0') {
      param_4 = param_4 + -1;
      if (param_4 == 0) {
        *(int *)(&DAT_00692fa0 + param_1 * 0x40) = FUN_00404210(*local.cursor) - 1;
        *(int *)(&DAT_00692fa4 + param_1 * 0x40) = local.total;
      }
      local.total = local.total + FUN_00404210(*local.cursor++);
    }
  }
  *(int *)(&DAT_00692f8c + param_1 * 0x40) =
       (*(int *)(&DAT_00692f74 + param_1 * 0x40) * 1) + ((local.width - local.total) >> 1);
  *(int *)(&DAT_00692f84 + param_1 * 0x40) = param_5;
  if (*(int *)(&DAT_00692f84 + param_1 * 0x40) != 0) {
    if ((*(int *)(&DAT_00692f70 + param_1 * 0x40) != -0x8000) &&
       (*(int *)(&DAT_00692f70 + param_1 * 0x40) != 0x11)) {
      *(int *)(&DAT_00692f7c + param_1 * 0x40) = *(int *)(&DAT_00692f74 + param_1 * 0x40) + 0x3c;
      *(int *)(&DAT_00692f80 + param_1 * 0x40) = *(int *)(&DAT_00692f78 + param_1 * 0x40) + 0x2c;
      *(int *)(&DAT_00692fa8 + param_1 * 0x40) = *(int *)(&DAT_00692f74 + param_1 * 0x40) + 0x3c;
    }
    if (param_5 < 0) {
      *(int *)(&DAT_00692f90 + param_1 * 0x40) = param_5;
      *(int *)(&DAT_00692f94 + param_1 * 0x40) = param_5 + -1;
    }
    else {
      *(int *)(&DAT_00692f90 + param_1 * 0x40) = param_5 + -1;
      *(int *)(&DAT_00692f94 + param_1 * 0x40) = param_5;
    }
    *(undefined4 *)(&DAT_00692f84 + param_1 * 0x40) = 1;
  }
  strcpy(&DAT_00690a10 + param_1 * 0x32,param_2);
}
