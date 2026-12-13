// MATCH: exact
// Oracle function at virtual address 0x00416930. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern int DAT_006e8b04;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00445cf0(undefined4 param_1,int param_2,int param_3,undefined1 param_4,int param_5, char param_6);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00416930(void)

{
  struct {
    int cc;
    int ss;
    int ff;
    int vv;
    int ii;
    int local_14;
    int local_10;
    int local_c;
    int local_4;
  } frame;
  
  frame.local_c = 0;
  frame.local_10 = 0;
  FUN_0044ad40(2,DAT_00715088 + -1,1);
  LoadStringA(DAT_006f7348,0x1915,&DAT_006dace0,0xff);
  frame.ii = (int)&DAT_006dace0;
  FUN_00406de0(frame.ii,0x14,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x134,&DAT_006dace0,0xff);
  frame.vv = (int)&DAT_006dace0;
  FUN_00406de0(frame.vv,0xb4,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x135,&DAT_006dace0,0xff);
  frame.ff = (int)&DAT_006dace0;
  FUN_00406de0(frame.ff,0x140,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x136,&DAT_006dace0,0xff);
  frame.ss = (int)&DAT_006dace0;
  FUN_00406de0(frame.ss,0x1cc,0x24,0,0xdc);
  for (; frame.local_c < 0xd; frame.local_c = frame.local_c + 1) {
    if ((&DAT_0069eb3b)[frame.local_c * 0xe78] != '\x02') {
      if (frame.local_c == DAT_006e8b04 + 0 + 0) {
        frame.local_4 = 0xdc;
        frame.local_14 = 0xdc;
      }
      else {
        frame.local_4 = 0xdc;
        frame.local_14 = 0xb;
      }
      FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[frame.local_c * 0xe78] * 0x14,0x14,
                   frame.local_10 * 0x10 + 0x41,0,frame.local_4);
      FUN_00445cf0(frame.local_c,frame.local_10,0,frame.local_14,0xffffffe2,0);
      FUN_00445cf0(frame.local_c,frame.local_10,1,frame.local_14,0xffffffe2,0);
      FUN_00445cf0(frame.local_c,frame.local_10,2,frame.local_14,0xffffffe2,0);
      frame.local_10 = frame.local_10 + 1;
    }
  }
  LoadStringA(DAT_006f7348,0x1916,&DAT_006dace0,0xff);
  frame.cc = (int)&DAT_006dace0;
  FUN_00406de0(frame.cc,0x14,0x154,0,0xdc);
}
