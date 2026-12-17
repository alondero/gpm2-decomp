// MATCH: exact
// Oracle function at virtual address 0x004fb310. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb30;
extern char DAT_0069f6f6;
extern char DAT_0069f708;
extern char DAT_0069f70a;
extern char DAT_0069f70c;
extern char DAT_0069f720;
extern char DAT_0069f966;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s__d___2d___3d_0071b604[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();
int strcpy();

void FUN_004fb310(int param_1)

{
  struct {
    int empty_format;
    int heading4;
    int heading3;
    int heading2;
    int heading1;
    int row;
    int record;
    int box_x;
    int time_x;
    char text[200];
    int y;
    int right_x;
    int left_x;
  } f;

  f.y = 0xbc;
  f.left_x = 0x2e;
  f.right_x = 0x50;
  f.time_x = 0xff;
  f.box_x = 0x12c;
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x2722,&DAT_006dace0,0xff);
  f.heading1 = (int)&DAT_006dace0;
  FUN_004039a0(f.heading1,f.left_x,f.y,0);
  f.y = f.y + 0x14;
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x272d,&DAT_006dace0,0xff);
  f.heading2 = (int)&DAT_006dace0;
  FUN_004039a0(f.heading2,f.left_x,f.y,0);
  LoadStringA(DAT_006f7348,0x272e,&DAT_006dace0,0xff);
  f.heading3 = (int)&DAT_006dace0;
  FUN_004039a0(f.heading3,f.right_x,f.y,0);
  LoadStringA(DAT_006f7348,0x2730,&DAT_006dace0,0xff);
  f.heading4 = (int)&DAT_006dace0;
  FUN_004039a0(f.heading4,f.time_x,f.y,0);
  f.y = f.y + 0x12;
  DAT_006dd4f8 = 0xb;
  for (f.row = 0; f.row < *(short *)(&DAT_0069f966 + DAT_006dc7e0 * 0xe78); f.row = f.row + 1) {
    f.record = (int)(&DAT_0069eb30 + (DAT_006dc7e0 * 0xe78 | 0) + f.row * 0x34 + 0xbc6);
    FUN_004037b0(f.row + 1,f.left_x,f.y,0);
    FUN_004039a0(FUN_004087b0((int)*(short *)f.record),f.right_x,f.y,0);
    if ((*(ushort *)(f.record + 0x2a) == 0) || (*(short *)(f.record + 0x12) == 9999)) {
      LoadStringA(DAT_006f7348,0x272b,&DAT_006dace0,0xff);
      f.empty_format = (int)&DAT_006dace0;
      strcpy(f.text,f.empty_format);
    }
    else {
      sprintf(f.text,s__d___2d___3d_0071b604,(int)*(short *)(f.record + 0x12),
              (int)*(short *)(f.record + 0x14),(int)*(short *)(f.record + 0x16));
    }
    FUN_004039a0(f.text,f.time_x,f.y,0);
    f.y = f.y + 0xf;
  }
  if (param_1 != 0) {
    FUN_0044d6a0(0x2d,0xb4,300,0xfa);
  }
}
