// MATCH: exact
// Oracle function at virtual address 0x004ad080. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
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

extern int DAT_0053e1cc;
extern char DAT_0053e1e0;
extern char DAT_0053e1f7;
extern char DAT_0053e20e;
extern char DAT_0053e225;
extern char DAT_0053e23c;
extern char DAT_0053e23d;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char DAT_007190d0;
extern char DAT_007190d4;
extern int _DAT_0053e190;
extern int _DAT_0053e194;
extern int _DAT_0053e198;
extern int _DAT_0053e19c;
extern int _DAT_0053e1a0;
extern int _DAT_0053e1a4;
extern int _DAT_0053e1a8;
extern int _DAT_0053e1b0;
extern int _DAT_0053e1b4;
extern int _DAT_0053e1b8;
extern int _DAT_0053e1bc;
extern int _DAT_0053e1c0;
extern int _DAT_0053e1c4;
extern short _DAT_0053e1c8;
extern short _DAT_0053e1ca;
extern int _DAT_0053e1d0;
extern int _DAT_0053e1d4;
extern int _DAT_0053e1d8;
extern char s___csu_00719100[];
extern char s___gcf_0071910c[];
extern char s___gps_007190d8[];
extern char s___tel_007190e4[];
extern unsigned char DAT_007190e0;
extern unsigned char DAT_007190fc;
extern unsigned char DAT_00719108;
extern unsigned char DAT_00719114;
int memset();
int strcpy();


void FUN_004ad080(undefined4 param_1,int param_2)

{
  struct {
    int ss;
    int ff;
    int vv;
    int ii;
    int cc;
    int outer;
    int inner;
  } frame;
  
  frame.outer = 0;
  memset(&DAT_0053e1e0,0x20,0x73);
  LoadStringA(DAT_006f7348,0x17ac,&DAT_006dace0,0xff);
  frame.cc = (int)&DAT_006dace0;
  strcpy(&(&DAT_0053e1e0)[0x2e],frame.cc);
  strcpy(&(&DAT_0053e1e0)[0x45],&DAT_007190d0);
  strcpy(&(&DAT_0053e1e0)[0x5c],&DAT_007190d4);
  if ((((param_2 == 1) || (param_2 == 0x80)) || (param_2 == 8)) || (param_2 == 4)) {
    LoadStringA(DAT_006f7348,0x17ad,&DAT_006dace0,0xff);
    frame.ii = (int)&DAT_006dace0;
    strcpy(&DAT_0053e1e0,frame.ii);
    strcpy(&(&DAT_0053e1e0)[0x17],s___gps_007190d8);
    DAT_0053e1cc = (int)&DAT_007190e0;
  }
  else if ((param_2 == 0x20) || (param_2 == 0x40)) {
    LoadStringA(DAT_006f7348,0x17ae,&DAT_006dace0,0xff);
    frame.vv = (int)&DAT_006dace0;
    strcpy(&DAT_0053e1e0,frame.vv);
    strcpy(&(&DAT_0053e1e0)[0x17],s___tel_007190e4);
    DAT_0053e1cc = (int)&DAT_007190fc;
  }
  else if ((param_2 == 0x200) || (param_2 == 0x100)) {
    LoadStringA(DAT_006f7348,0x17af,&DAT_006dace0,0xff);
    frame.ff = (int)&DAT_006dace0;
    strcpy(&DAT_0053e1e0,frame.ff);
    strcpy(&(&DAT_0053e1e0)[0x17],s___csu_00719100);
    DAT_0053e1cc = (int)&DAT_00719108;
  }
  else {
    LoadStringA(DAT_006f7348,0x17b0,&DAT_006dace0,0xff);
    frame.ss = (int)&DAT_006dace0;
    strcpy(&DAT_0053e1e0,frame.ss);
    strcpy(&(&DAT_0053e1e0)[0x17],s___gcf_0071910c);
    DAT_0053e1cc = (int)&DAT_00719114;
  }
  DAT_0053e1cc = &(&DAT_0053e1e0)[0x17];
  for (frame.outer = 0; frame.outer < 5; frame.outer = frame.outer + 1) {
    for (frame.inner = 0; frame.inner < 0x16; frame.inner = frame.inner + 1) {
      if ((&DAT_0053e1e0)[frame.inner + frame.outer * 0x17] == '\0') {
        (&DAT_0053e1e0)[frame.inner + frame.outer * 0x17] = 0x20;
      }
    }
    (&DAT_0053e1e0)[frame.inner + frame.outer * 0x17] = 0;
  }
  DAT_0053e23c = 0;
  DAT_0053e23d = 0;
  _DAT_0053e190 = 0x4c;
  _DAT_0053e194 = param_1;
  _DAT_0053e198 = 0;
  _DAT_0053e19c = &DAT_0053e1e0;
  _DAT_0053e1a0 = 0;
  _DAT_0053e1a4 = 0;
  _DAT_0053e1a8 = 1;
  _DAT_0053e1b0 = 0x104;
  _DAT_0053e1b4 = 0;
  _DAT_0053e1b8 = 0x200;
  _DAT_0053e1bc = 0;
  _DAT_0053e1c0 = 0;
  _DAT_0053e1c4 = 0;
  _DAT_0053e1c8 = 0;
  _DAT_0053e1ca = 0;
  _DAT_0053e1d0 = 0;
  _DAT_0053e1d4 = 0;
  _DAT_0053e1d8 = 0;
}
