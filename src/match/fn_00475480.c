// MATCH: exact
// Oracle function at virtual address 0x00475480. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern short DAT_0069eb24;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char DAT_00716260;
extern char DAT_00716278;
int sprintf();
int strcat();
int strcpy();

char * FUN_00475480(char *param_1)

{
  struct {
    char *tailtext;
    char *defaulttext;
    char *case3text;
    char *case2text;
    char *case1text;
  } frame;
  
  switch ((byte)(&DAT_00716260)[DAT_0069eb24]) {
  case 1:
    LoadStringA(DAT_006f7348,0x17df,&DAT_006dace0,0xff);
    frame.case1text = &DAT_006dace0;
    strcpy(param_1,frame.case1text);
    break;
  case 2:
    LoadStringA(DAT_006f7348,0x17e0,&DAT_006dace0,0xff);
    frame.case2text = &DAT_006dace0;
    strcpy(param_1,frame.case2text);
    break;
  case 3:
    LoadStringA(DAT_006f7348,0x17e1,&DAT_006dace0,0xff);
    frame.case3text = &DAT_006dace0;
    strcpy(param_1,frame.case3text);
    break;
  default:
    LoadStringA(DAT_006f7348,0x17e2,&DAT_006dace0,0xff);
    frame.defaulttext = &DAT_006dace0;
    sprintf(param_1,frame.defaulttext,(uint)(byte)(&DAT_00716260)[DAT_0069eb24]);
    break;
  }
  LoadStringA(DAT_006f7348,(byte)(&DAT_00716278)[DAT_0069eb24] + 0x840,&DAT_006dace0,0xff);
  frame.tailtext = &DAT_006dace0;
  strcat(param_1,frame.tailtext);
  return param_1;
}
