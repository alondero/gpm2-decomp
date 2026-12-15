// MATCH: exact
// Oracle function at virtual address 0x0041ec30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069d240;
extern char DAT_0069d241;
extern char DAT_0069d250;
extern char DAT_0069dc50;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb3b;
extern char DAT_006ac4e0;
extern char DAT_006ac4e1;
extern char DAT_006ac4f0;
extern char DAT_006aceb0;
extern char DAT_006ad150;
extern char DAT_006ad151;
extern char DAT_006ad160;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
extern char DAT_006b3d30;
extern char DAT_006b3d31;
extern char DAT_006b3d40;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern char DAT_00715dfc;
extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0041d4d0(int param_1,uint param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int strcpy();

void FUN_0041ec30(int param_1,int param_2)

{
  struct {
    int cache;
    int rowtext;
    int row;
    char text[52];
    int value;
    int y;
    int name;
    int color;
    int x;
    int dead8;
    int y2;
  } frame;
  
  frame.y = 0x49;
  frame.y2 = 0x99;
  frame.x = 0xe6;
  LoadStringA(DAT_006f7348,0x25e4,&DAT_006dace0,0xff);
  frame.cache = (int)&DAT_006dace0;
  strcpy(frame.text,(char *)frame.cache);
  frame.y = frame.y + (param_1 << 4);
  if ((param_1 == -1) && (DAT_0069c994 == 0)) {
    LoadStringA(DAT_006f7348,0x1942,&DAT_006dace0,0xff);
    frame.rowtext = (int)&DAT_006dace0;
    frame.name = &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14;
    frame.value = -1;
    if (DAT_0069c998 == -1) {
      frame.color = 0xdc;
    }
    else {
      frame.color = 0xb;
    }
  }
  else {
    if (DAT_0069c994 == 0) {
      frame.dead8 = 0xf;
    }
    else {
      param_1 = param_1 + 0x10;
      frame.dead8 = 0x20;
    }
    frame.row = param_1;
    if (DAT_0069c998 + DAT_0069c994 == frame.row) {
      frame.color = 0xdc;
    }
    else {
      if (FUN_0041d4d0((int)DAT_006e9328,frame.row) != 0xe) {
        frame.color = 100;
      }
      else {
        frame.color = 0xb;
      }
    }
    switch(DAT_006e9328) {
    case '\x04':
      frame.rowtext = &DAT_006b10e0 + (char)(&DAT_006b3d30)[frame.row * 0x4c] * 0x14;
      frame.name = &DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_006b3d31)[frame.row * 0x4c] * 0xe78] * 0x14;
      frame.value = (int)(char)(&DAT_006b3d40)[frame.row * 0x4c];
      if (((uint)(byte)(&DAT_0069eb3b)[(char)(&DAT_006b3d31)[frame.row * 0x4c] * 0xe78] == '\x02') ||
         ((&DAT_006b3d31)[frame.row * 0x4c] == '\r')) {
        frame.name = frame.text;
      }
      break;
    case '\x05':
      frame.rowtext = &DAT_006aceb0 + (char)(&DAT_006ac4e0)[frame.row * 0x4c] * 0x14;
      frame.name = &DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_006ac4e1)[frame.row * 0x4c] * 0xe78] * 0x14;
      frame.value = (int)(char)(&DAT_006ac4f0)[frame.row * 0x4c];
      if (((uint)(byte)(&DAT_0069eb3b)[(char)(&DAT_006ac4e1)[frame.row * 0x4c] * 0xe78] == '\x02') ||
         ((&DAT_006ac4e1)[frame.row * 0x4c] == '\r')) {
        frame.name = frame.text;
      }
      break;
    case '\x06':
      frame.rowtext = &DAT_0069dc50 + (char)(&DAT_006ad150)[frame.row * 0x4c] * 0x14;
      frame.name = &DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_006ad151)[frame.row * 0x4c] * 0xe78] * 0x14;
      frame.value = (int)(char)(&DAT_006ad160)[frame.row * 0x4c];
      if (((uint)(byte)(&DAT_0069eb3b)[(char)(&DAT_006ad151)[frame.row * 0x4c] * 0xe78] == '\x02') ||
         ((&DAT_006ad151)[frame.row * 0x4c] == '\r')) {
        frame.name = frame.text;
      }
      break;
    case '\a':
      frame.rowtext = &DAT_006b30e0 + (char)(&DAT_0069d240)[frame.row * 0x4e] * 0x14;
      frame.name = &DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_0069d241)[frame.row * 0x4e] * 0xe78] * 0x14;
      frame.value = (int)(char)(&DAT_0069d250)[frame.row * 0x4e];
      if (((uint)(byte)(&DAT_0069eb3b)[(char)(&DAT_0069d241)[frame.row * 0x4e] * 0xe78] == '\x02') ||
         ((&DAT_0069d241)[frame.row * 0x4e] == '\r')) {
        frame.name = frame.text;
      }
      break;
    }
  }
  FUN_00406de0(frame.rowtext,0x14,frame.y,0,frame.color);
  FUN_00406de0(frame.name,frame.y2,frame.y,0,frame.color);
  if (frame.value < 0) {
    FUN_00406de0(&DAT_00715dfc,frame.x,frame.y,0,frame.color);
  }
  else if (frame.color == 0xdc) {
    FUN_00406de0((&PTR_s_xxxxxxxxxx_007160f0)[frame.value],frame.x,frame.y,0,frame.color);
  }
  else {
    FUN_00406de0((&PTR_s_Fair_0071cd30)[frame.value],frame.x,frame.y,0,frame.color);
  }
  if (param_2 != 0) {
    FUN_0044d6a0(DAT_006e8eec,frame.y + DAT_006be744,DAT_006f734c,0x10);
  }
}
