// MATCH: exact
// Oracle function at virtual address 0x004494d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e5764;
extern unsigned int DAT_006e576c;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e57e4;
extern unsigned int DAT_006e57ec;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00411340(int param_1);
int FUN_004497d0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined1 param_5,int param_6);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_004494d0(void)

{
  struct {
    int ccccc;
    int cccc;
    int cc;
    int ss;
    int ff;
    int row;
    int position;
    int x1;
    int x2;
    int x3;
  } frame;
  
  frame.row = 0;
  frame.x1 = 0xb4;
  frame.x2 = 0x140;
  frame.x3 = 0x1cc;
  FUN_00411340(0);
  FUN_0044ad40(1,1,1);
  FUN_0044ad40(2,2,1);
  FUN_0044ad40(3,3,1);
  LoadStringA(DAT_006f7348,0x2689,&DAT_006dace0,0xff);
  frame.ff = (int)&DAT_006dace0;
  FUN_00406de0(frame.ff,0x14,0x14,0,0xdc);
  LoadStringA(DAT_006f7348,0x124c,&DAT_006dace0,0xff);
  frame.ss = (int)&DAT_006dace0;
  FUN_00406de0(frame.ss,0x14,0x28,0,0xdc);
  LoadStringA(DAT_006f7348,0x124d,&DAT_006dace0,0xff);
  frame.cc = (int)&DAT_006dace0;
  FUN_00406de0(frame.cc,0xb4,0x28,0,0xdc);
  LoadStringA(DAT_006f7348,0x124e,&DAT_006dace0,0xff);
  frame.cccc = (int)&DAT_006dace0;
  FUN_00406de0(frame.cccc,0x140,0x28,0,0xdc);
  LoadStringA(DAT_006f7348,0x124f,&DAT_006dace0,0xff);
  frame.ccccc = (int)&DAT_006dace0;
  FUN_00406de0(frame.ccccc,0x1cc,0x28,0,0xdc);
  for (; frame.row < 0xd; frame.row = frame.row + 1) {
    frame.position = frame.row * 0x10 + 0x40 + DAT_006be744;
    DAT_006dd4f8 = 0xdc;
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[frame.row * 0xe78] * 0x14,
                 DAT_006e8eec + 0x14,frame.position,0);
    FUN_004497d0(frame.row,0,frame.x1 + DAT_006e8eec,frame.position,0xb,0);
    FUN_004497d0(frame.row,1,frame.x2 + DAT_006e8eec,frame.position,0xb,0);
    FUN_004497d0(frame.row,2,frame.x3 + DAT_006e8eec,frame.position,0xb,0);
  }
  for (frame.row = 0; frame.row < 0xd; frame.row = frame.row + 1) {
    frame.position = frame.row * 0x10 + 0x40 + DAT_006be744;
    FUN_00405530(DAT_006e5764 + -1,frame.position + 0x10,DAT_006e576c + -1,frame.position + 0x10,0xe);
    FUN_00405530(DAT_006e57a4 + -1,frame.position + 0x10,DAT_006e57ac + -1,frame.position + 0x10,0xe);
    FUN_00405530(DAT_006e57e4 + -1,frame.position + 0x10,DAT_006e57ec + -1,frame.position + 0x10,0xe);
  }
}
