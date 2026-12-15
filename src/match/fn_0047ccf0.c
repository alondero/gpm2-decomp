// MATCH: exact
// Oracle function at virtual address 0x0047ccf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00680380;
extern unsigned char DAT_0069ee10;
extern unsigned char DAT_0069ee24;
extern unsigned char DAT_0069ee88;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
undefined * FUN_004a6370(undefined4 param_1);
int sprintf();

void FUN_0047ccf0(int param_1,int param_2,int param_3)

{
  struct {
    int ss;
    int ff;
    int vv;
    int row_y;
    int twenty;
    int drawn_width;
    char text[100];
  } frame;
  
  frame.twenty = 0x14;
  frame.row_y = param_1 * 0x10 + 0x50;
  if (param_1 == -1) {
  }
  else {
    if (param_3 != 0) {
      FUN_0049d850(frame.twenty,frame.row_y,0xe1,0x10);
    }
    if (param_2 != 0) {
      DAT_006dd4f8 = 0xdc;
    }
    else {
      if ((&DAT_00680380)[param_1] == '\0') {
        DAT_006dd4f8 = 0xb;
      }
      else {
        DAT_006dd4f8 = 0xb;
      }
    }
    frame.drawn_width = FUN_004037b0(param_1 + 1,frame.twenty,frame.row_y,0);
    LoadStringA(DAT_006f7348,param_1 + 0x901,&DAT_006dace0,0xff);
    frame.vv = (int)&DAT_006dace0;
    FUN_004039a0(frame.vv,0x23,frame.row_y,0);
    if ((&DAT_00680380)[param_1] == '\0') {
    }
    else {
      if ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + param_1] == 0xff) {
      }
      else {
        if ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + param_1] == '\x1a') {
          LoadStringA(DAT_006f7348,0x3b31,&DAT_006dace0,0xff);
          frame.ff = (int)&DAT_006dace0;
          sprintf(frame.text,frame.ff,FUN_004a6370(*(undefined4 *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78 + param_1 * 4)),
                  (&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + param_1]);
        }
        else {
          LoadStringA(DAT_006f7348,0x3b2a,&DAT_006dace0,0xff);
          frame.ss = (int)&DAT_006dace0;
          sprintf(frame.text,frame.ss,FUN_004a6370(*(undefined4 *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78 + param_1 * 4)),
                  (&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + param_1]);
        }
        FUN_004039a0(frame.text,0x82,frame.row_y,0);
      }
    }
    if (param_3 != 0) {
      FUN_0044d6a0(frame.twenty,frame.row_y,0xe1,0x10);
    }
  }
}
