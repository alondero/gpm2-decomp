// MATCH: exact
// Oracle function at virtual address 0x0041ac80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb8a;
extern unsigned char DAT_006adb8b;
extern unsigned int DAT_006b7430;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0();
undefined * FUN_004087b0();
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_0041ac80(int param_1,int param_2)

{
  struct {
    int ff;
    int ii;
    int vv;
    int row;
    int y;
    int x;
    int end;
  } frame;
  
  frame.row = DAT_0069c994;
  frame.y = 0x55;
  frame.end = DAT_0069c998;
  frame.x = 0x154;
  if (param_1 != 0) {
    FUN_0049d850(0x1e,100,0x176,0xcd);
  }
  if (frame.row + 10 < frame.end) {
    frame.end = frame.row + 10;
  }
  for (; (frame.row + 0) < frame.end; frame.row = frame.row + 1) {
    frame.y = frame.y + 0x14;
    FUN_00406de0(FUN_004087b0((&DAT_006b7430)[frame.row]),0x23,frame.y,0,0xb);
    FUN_00406de0(&DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)
                             [(uint)(byte)(&DAT_006adb21)[(&DAT_006b7430)[frame.row] * 0xae] * 0xe78]
                 * 0x14,0x9b,frame.y,0,0xb);
    if ((&DAT_006adb8a)[(&DAT_006b7430)[frame.row] * 0xae] == '\0') {
      LoadStringA(DAT_006f7348,0x23b3,&DAT_006dace0,0xff);
      frame.vv = (int)&DAT_006dace0;
      FUN_00406de0(frame.vv,0xfa,frame.y,0,0xb);
    }
    else {
      LoadStringA(DAT_006f7348,0x235e,&DAT_006dace0,0xff);
      frame.ii = (int)&DAT_006dace0;
      FUN_00406de0(frame.ii,0xfa,frame.y,0,0xb);
    }
    if ((&DAT_006adb8a)[(&DAT_006b7430)[frame.row] * 0xae] == 'd') {
      LoadStringA(DAT_006f7348,0xc85,&DAT_006dace0,0xff);
      frame.ff = (int)&DAT_006dace0;
      FUN_004039a0(frame.ff,frame.x,frame.y,0);
    }
    else {
      FUN_004037b0((int)(char)(&DAT_006adb8b)[(&DAT_006b7430)[frame.row] * 0xae],frame.x,frame.y,0);
    }
  }
  if (param_2 != 0) {
    FUN_0044d6a0(0x1e,100,0x176,0xcd);
  }
}
