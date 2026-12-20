// MATCH: exact
// Oracle function at virtual address 0x004e0fa0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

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
#define SEXT14(x) ((int)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_005c80fa;
extern unsigned char DAT_005c8100;
extern short DAT_006dc7e0;
extern unsigned char DAT_00715008;
extern unsigned char DAT_00716122;
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_004e1190(char *param_1);
int strcat();
int strcpy();

undefined4
FUN_004e0fa0(LPCSTR param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  char gg [100];
  char *ww;
  UINT jj;
  int mm;
  HFILE pp;
  
  switch (DAT_005c80fa) {
  case 0x25:
  case 0x26:
  case 0x27:
    DAT_005c8100 = 0;
    break;
  default:
    FUN_00403340(param_1,&DAT_005c8100,5000);
    pp = _lopen(param_1,0);
    if (pp == -1) {
      strcpy(gg,&DAT_00715008);
      strcat(gg,param_1);
      pp = _lopen(gg,0);
      if (pp == -1) {
        return 0;
      }
    }
    jj = _lread(pp,&DAT_005c8100,5000);
    _lclose(pp);
    ww = &DAT_005c8100;
    for (mm = 0; mm < ((int)jj + 0); mm = mm + 1) {
      if (*ww == '\r') {
        *ww++ = ' ';
      }
      else if (*ww == '\n') {
        *ww++ = '~';
      }
      else if (*ww == '\x1a') break;
      else ww++;
    }
    *ww = '\0';
    break;
  }
  switch (DAT_005c80fa) {
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
    break;
  default:
    *(uint *)(&DAT_00716122 + DAT_006dc7e0 * 4) |= 1 << (DAT_005c80fa - 0x14);
  }
  FUN_004e1190(&DAT_005c8100);
  return FUN_00406de0(&DAT_005c8100,param_2,param_3,param_4,param_5);
}
