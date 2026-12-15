// MATCH: exact
// Oracle function at virtual address 0x0045efe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0068040c;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ea90(undefined4 param_1);
int FUN_00450160(int param_1,int param_2);
int FUN_00450270(int param_1,int param_2);
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_004544d0(void);
int FUN_00457870(void);
int FUN_0045ee00(int param_1,int param_2);

void FUN_0045efe0(void)

{
  struct {
    int ss;
    int ff;
    int previous;
  } frame;
  
  switch (DAT_00715090) {
  case 1:
    DAT_0069c994 = DAT_0068040c;
    FUN_00406e20(0);
    break;
  case 0:
    if ((&DAT_0069eb3b)[*(int *)(&DAT_006e574c + (DAT_0069c994 + 2) * 0x40) * 0xe78] == '\x02') {
      LoadStringA(DAT_006f7348,0x1ac5,&DAT_006e8a00,0xff);
      frame.ff = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x8ac,&DAT_006dace0,0xff);
      frame.ss = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,frame.ss,frame.ff,0);
    }
    else {
      DAT_0069c994 = *(int *)(&DAT_006e574c + (DAT_0069c994 + 2) * 0x40);
      FUN_00406e20(0);
      if ((&DAT_0068040c)[0] != DAT_0069c994) {
        if (DAT_00695f00 == FUN_004544d0) {
          FUN_00453b20();
          if (DAT_006dc7e0 == DAT_0069c994) {
            FUN_00450270(0x15,0);
            FUN_00450270(0x14,0);
          }
          else {
            FUN_00450160(0x14,0);
            FUN_00450160(0x15,0);
          }
        }
        else if (DAT_00695f00 == FUN_00457870) {
          FUN_00453a20();
          if (DAT_006dc7e0 == DAT_0069c994) {
            FUN_00450270(0x13,0);
            FUN_00450270(0x18,0);
          }
          else {
            FUN_00450160(0x13,0);
            FUN_00450160(0x18,0);
          }
        }
        FUN_0044ea90(0);
      }
    }
    break;
  default:
    if (DAT_00715090 + -2 != DAT_0069c994) {
      frame.previous = DAT_0069c994;
      DAT_0069c994 = 0xffffffff;
      FUN_0045ee00(frame.previous,1);
      DAT_0069c994 = DAT_00715090 + -2;
      FUN_0045ee00(DAT_0069c994,1);
    }
    break;
  }
}
