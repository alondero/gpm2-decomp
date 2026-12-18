// MATCH: exact
// Oracle function at virtual address 0x004eeec0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern int DAT_005b022c;
extern char DAT_005b0230;
extern int DAT_005b0234;
extern int DAT_005b0238;
extern char DAT_005b0240;
extern char DAT_005b0310;
extern short DAT_005b0b04;
extern char DAT_006dace0;
extern char DAT_006dace1;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_0071b208;
extern int _DAT_005b0228;
extern char s_main_d_pcx_0071b25c[];
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004eec70(void);
int sprintf();


void FUN_004eeec0(void)

{
  struct {
    int saved;
    int deadcopy;
    int i;
    int color;
    int x;
    char filename[52];
    int y;
    char *cursor;
  } f;
  
  f.y = (int)(unsigned int)(ushort)DAT_005b0b04;
  f.deadcopy = (int)(unsigned int)(unsigned char)DAT_005b0230;
  f.x = 5000;
  DAT_005b0238 = DAT_005b0238 + 1;
  if (DAT_005b0238 >= 3) {
    DAT_005b0238 = 0;
    sprintf(f.filename,s_main_d_pcx_0071b25c,DAT_0071b208);
    if (DAT_0071b208 == 1) {
      FUN_00411d80(f.filename,4);
    }
    else {
      FUN_00411d80(f.filename,0x14);
    }
    DAT_0071b208 = DAT_0071b208 + 1;
    if (0x14 < DAT_0071b208) {
      DAT_0071b208 = 1;
    }
    f.x = f.x + *(int *)(&DAT_005b0310 + DAT_005b022c * 4);
    f.y = 0x14;
    f.y = f.y + ((0xe - *(int *)(&DAT_005b0240 + DAT_005b022c * 4)) / 2) * 0x17;
    for (f.i = 0; f.i < *(int *)(&DAT_005b0240 + DAT_005b022c * 4); f.i = f.i + 1, f.x = f.x + 1) {
      LoadStringA(DAT_006f7348,f.x,&DAT_006dace0,0xff);
      f.cursor = &DAT_006dace0;
      if (*f.cursor == '*') {
        f.color = 0xe0;
        f.cursor = f.cursor + 1;
      }
      else {
        f.color = 0xdc;
      }
      DAT_006dd4f8 = 10;
      FUN_00403d00(f.cursor,0x142,f.y + 2,9);
      DAT_006dd4f8 = f.color;
      FUN_00403d00(f.cursor,0x140,f.y,9);
      f.y = f.y + 0x20;
    }
    f.saved = DAT_005b022c;
    DAT_005b022c = DAT_005b022c + 1;
    if ((&DAT_005b0234)[0] <= f.saved) {
      DAT_005b022c = 0;
      FUN_004eec70();
    }
    else {
      FUN_0044d6a0(0,0,0x280,0x1cc);
    }
  }
  else {
    _DAT_005b0228 = _DAT_005b0228 + -1;
  }
}
