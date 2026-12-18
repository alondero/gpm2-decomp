// MATCH: exact
// Oracle function at virtual address 0x00470270. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memmove
#undef strcpy
#undef strlen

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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_006803b8;
extern int DAT_006803c0;
extern int DAT_006803c4;
extern char DAT_006803d0;
extern char DAT_006803d1;
extern int (*DAT_00695f04)();
extern int (*DAT_006be6f4)();
extern char DAT_006e89ef;
extern char DAT_006e8ef0;
extern int DAT_00715078;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00470430(char *param_1,uint param_2);
int memmove();
int strcpy();
int strlen();

void FUN_00470270(int param_1)

{
  int local_8;
  
  DAT_006e8ef0 = DAT_006e89ef;
  if ((param_1 == 1) && ((&DAT_006803d0)[0] != '\0')) {
    if ((DAT_006803c4 & 8) != 0) {
      strcpy(DAT_006803b8,&DAT_006803d0);
    }
    else {
      local_8 = 0;
      while (((int)strlen(&DAT_006803d0) > local_8) && ((&DAT_006803d0)[local_8] != '\0')) {
        if ((&DAT_006803d0)[local_8] == ',') {
          memmove(&DAT_006803d0 + local_8,&(&DAT_006803d0)[local_8 + 1],strlen(&(&DAT_006803d0)[local_8 + 1]) + 1);
        }
        else {
          local_8 = local_8 + 1;
        }
      }
      strcpy(DAT_006803b8,&DAT_006803d0);
    }
  }
  FUN_00470430(DAT_006803b8,DAT_006803c4 | 2);
  DAT_00715078 = 0;
  if (DAT_006e8ef0 == '\n') {
    if (DAT_00715090 == -1) {
      DAT_00715090 = DAT_006803c0;
      (*DAT_006be6f4)();
      DAT_00715090 = 0xffffffff;
      (*DAT_006be6f4)();
    }
    else {
      DAT_00715090 = DAT_006803c0;
      (*DAT_006be6f4)();
    }
  }
  else if (DAT_00717610 == -1) {
    DAT_00717610 = DAT_006803c0;
    (*DAT_00695f04)();
    DAT_00717610 = 0xffffffff;
    (*DAT_00695f04)();
  }
  else {
    DAT_00717610 = DAT_006803c0;
    (*DAT_00695f04)();
  }
  DAT_00715090 = 9999;
  DAT_00717610 = 9999;
}
