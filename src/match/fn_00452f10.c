// MATCH: exact
// Oracle function at virtual address 0x00452f10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a6;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern char s________0071766c[];
extern char s_________00717664[];
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();
int strcpy();

void FUN_00452f10(uint param_1,int param_2)

{
  struct {
    int vv;
    int ff;
    int selected;
    int row_y;
    char text[200];
    int row;
  } frame;
  
  frame.row_y = param_1 * 0x12 + 0x32;
  if (param_2 != 0) {
    FUN_00409ad0(DAT_006e8eec + 0x14,frame.row_y * 1 + DAT_006be744,100,0x10,0x700);
  }
  if (param_1 == DAT_006e8b04) {
    DAT_006dd4f8 = -0x24;
  }
  else {
    DAT_006dd4f8 = '\v';
  }
  frame.selected = -1;
  FUN_00406de0(&DAT_0069e890 + param_1 * 0x14,0x14,param_1 * 0x12 + 0x32,0,DAT_006dd4f8);
  if ((byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] == param_1) {
    frame.selected = (int)DAT_006dc7e0;
  }
  else {
    for (frame.row = 0; frame.row < 0xd; frame.row = frame.row + 1) {
      if (((byte)(&DAT_0069eb35)[frame.row * 0xe78] == param_1) &&
         ((&DAT_0069eb3b)[frame.row * 0xe78] != '\x02')) {
        frame.selected = frame.row;
        break;
      }
    }
  }
  if (frame.selected == -1) {
    FUN_00406de0(s_________00717664,0x87,param_1 * 0x12 + 0x32,0,DAT_006dd4f8);
  }
  else {
    FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[frame.selected * 0xe78] * 0x14,0x87,
                 param_1 * 0x12 + 0x32,0,DAT_006dd4f8);
  }
  if (frame.selected == -1) {
    strcpy(frame.text,s________0071766c);
  }
  else {
    if ((&DAT_0069eb3b)[frame.selected * 0xe78] != '\x02') {
      LoadStringA(DAT_006f7348,0x17a4,&DAT_006dace0,0xff);
      frame.ff = (int)&DAT_006dace0;
      sprintf(frame.text,frame.ff,(byte)(&DAT_0069f2a6)[frame.selected * 0xe78] + 1);
    }
    else {
      LoadStringA(DAT_006f7348,0x17a5,&DAT_006dace0,0xff);
      frame.vv = (int)&DAT_006dace0;
      strcpy(frame.text,frame.vv);
    }
  }
  FUN_00406de0(frame.text,0xf5,param_1 * 0x12 + 0x32,0,DAT_006dd4f8);
  if (param_2 != 0) {
    FUN_0044d6a0(DAT_006e8eec + 0x14,frame.row_y * 1 + DAT_006be744,0x11d,0x10);
  }
}
