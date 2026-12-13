// MATCH: exact
// Oracle function at virtual address 0x004b79b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _itoa _itoa_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _itoa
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
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_005caf70;
extern unsigned char DAT_00719760;
extern unsigned char DAT_00719768;
extern unsigned char DAT_0071976c;
extern unsigned char DAT_00719770;
extern unsigned char DAT_00719774;
extern char s__wav__00719778[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b79b0(int param_1,char param_2,char param_3)

{
  struct {
    char text[20];
    char number[12];
  } local_20;
  
  strcpy(local_20.text,&DAT_00719760);
  if (0 < param_1) {
    _itoa(param_1,local_20.number,10);
    strcat(local_20.text,local_20.number);
  }
  switch(param_3) {
  case 1:
    strcat(local_20.text,&DAT_00719768);
    break;
  case 2:
    strcat(local_20.text,&DAT_0071976c);
    break;
  case 3:
    strcat(local_20.text,&DAT_00719770);
    break;
  case 4:
    strcat(local_20.text,&DAT_00719774);
    break;
  default:
    break;
  }
  strcat(local_20.text,s__wav__00719778);
  if (param_2 == '\0') {
    strcpy(&DAT_005caf70,local_20.text);
  }
  else {
    strcat(&DAT_005caf70,local_20.text);
  }
}
