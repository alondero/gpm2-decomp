// MATCH: exact
// Oracle function at virtual address 0x00431410. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_0069df01;
extern unsigned char DAT_0069df04;
extern unsigned short _DAT_0069def2;
extern unsigned short _DAT_0069def4;
extern unsigned short _DAT_0069df12;
extern unsigned short _DAT_0069df14;
extern unsigned short _DAT_0069df32;
extern unsigned short _DAT_0069df34;
extern unsigned short _DAT_0069df52;
extern unsigned short _DAT_0069df54;
extern unsigned short _DAT_0069df72;
extern unsigned short _DAT_0069df74;
extern unsigned short _DAT_0069df92;
extern unsigned short _DAT_0069df94;
extern unsigned short _DAT_0069dfb2;
extern unsigned short _DAT_0069dfb4;
extern unsigned short _DAT_0069dfd2;
extern unsigned short _DAT_0069dfd4;
extern unsigned short _DAT_0069dff2;
extern unsigned short _DAT_0069dff4;
extern unsigned short _DAT_0069e012;
extern unsigned short _DAT_0069e014;
extern unsigned short _DAT_0069e032;
extern unsigned short _DAT_0069e034;
extern unsigned short _DAT_0069e052;
extern unsigned short _DAT_0069e054;
extern unsigned short _DAT_0069e072;
extern unsigned short _DAT_0069e074;
extern unsigned short _DAT_0069e092;
extern unsigned short _DAT_0069e094;
extern unsigned short _DAT_0069e0b2;
extern unsigned short _DAT_0069e0b4;
extern unsigned short _DAT_0069e0d2;
extern unsigned short _DAT_0069e0d4;
int FUN_00430c60(void);
int FUN_00431780(void);


void FUN_00431410(void)

{
  byte gg [16];
  int ww;
  undefined1 jj [16];
  undefined4 mm [16];
  byte pp [32];
  
  ww = 0;
  gg[0] = 9;
  gg[1] = 4;
  gg[2] = 0xf;
  gg[3] = 4;
  gg[4] = 0xd;
  gg[5] = 6;
  gg[6] = 6;
  gg[7] = 0xd;
  gg[8] = 9;
  gg[9] = 4;
  gg[10] = 2;
  gg[0xb] = 2;
  gg[0xc] = 0xd;
  gg[0xd] = 0xd;
  gg[0xe] = 4;
  gg[0xf] = 0xd;
  pp[0] = 2;
  pp[1] = 2;
  pp[2] = 2;
  pp[3] = 1;
  pp[4] = 0;
  pp[5] = 1;
  pp[6] = 2;
  pp[7] = 0;
  pp[8] = 2;
  pp[9] = 1;
  pp[10] = 1;
  pp[0xb] = 2;
  pp[0xc] = 1;
  pp[0xd] = 1;
  pp[0xe] = 0;
  pp[0xf] = 0;
  pp[0x10] = 9;
  pp[0x11] = 6;
  pp[0x12] = 7;
  pp[0x13] = 5;
  pp[0x14] = 6;
  pp[0x15] = 4;
  pp[0x16] = 8;
  pp[0x17] = 3;
  pp[0x18] = 7;
  pp[0x19] = 7;
  pp[0x1a] = 6;
  pp[0x1b] = 7;
  pp[0x1c] = 5;
  pp[0x1d] = 4;
  pp[0x1e] = 5;
  pp[0x1f] = 6;
  mm[0] = 0;
  mm[1] = 3000000;
  mm[2] = 0;
  mm[3] = 1500000;
  mm[4] = 2000000;
  mm[5] = 1000000;
  mm[6] = 4000000;
  mm[7] = 750000;
  mm[8] = 0;
  mm[9] = 0x225510;
  mm[10] = 0x1ab3f0;
  mm[0xb] = 10000;
  mm[0xc] = 3500000;
  mm[0xd] = 2500000;
  mm[0xe] = 900000;
  mm[0xf] = 500000;
  jj[0] = 0;
  jj[1] = 1;
  jj[2] = 2;
  jj[3] = 3;
  jj[4] = 4;
  jj[5] = 5;
  jj[6] = 6;
  jj[7] = 7;
  jj[8] = 8;
  jj[9] = 9;
  jj[10] = 10;
  jj[0xb] = 0xb;
  jj[0xc] = 2;
  jj[0xd] = 2;
  jj[0xe] = 0xe;
  jj[0xf] = 0xf;
  for (; ww < 0x10; ww = ww + 1) {
    *(ushort *)(&DAT_0069defe + ww * 0x20) = (ushort)gg[ww];
    *(ushort *)(&DAT_0069df04 + ww * 0x20) = (ushort)pp[ww];
    *(undefined4 *)(&DAT_0069def6 + ww * 0x20) = 0;
    if (*(short *)(&DAT_0069df04 + ww * 0x20) < 2) {
      *(undefined4 *)(&DAT_0069def6 + ww * 0x20) = mm[ww];
    }
    (&DAT_0069df01)[ww * 0x20] = pp[ww + 0x10];
    (&DAT_0069defd)[ww * 0x20] = jj[ww];
  }
  _DAT_0069def4 = 0x87;
  _DAT_0069df14 = 0x7d;
  _DAT_0069df34 = 0x82;
  _DAT_0069df54 = 0x99;
  _DAT_0069df74 = 0x7f;
  _DAT_0069df94 = 0x9d;
  _DAT_0069dfb4 = 0x8e;
  _DAT_0069dfd4 = 0x7e;
  _DAT_0069dff4 = 0x85;
  _DAT_0069e014 = 0x99;
  _DAT_0069e034 = 0x8d;
  _DAT_0069e054 = 0x7b;
  _DAT_0069e074 = 0x82;
  _DAT_0069e094 = 0x82;
  _DAT_0069e0b4 = 0x6e;
  _DAT_0069e0d4 = 0xaf;
  _DAT_0069def2 = 0x2c6;
  _DAT_0069df12 = 0x29e;
  _DAT_0069df32 = 0x2a8;
  _DAT_0069df52 = 0x2a3;
  _DAT_0069df72 = 0x294;
  _DAT_0069df92 = 0x2da;
  _DAT_0069dfb2 = 700;
  _DAT_0069dfd2 = 0x280;
  _DAT_0069dff2 = 0x2b2;
  _DAT_0069e012 = 0x2d0;
  _DAT_0069e032 = 0x2c6;
  _DAT_0069e052 = 0x2b7;
  _DAT_0069e072 = 0x2ad;
  _DAT_0069e092 = 0x280;
  _DAT_0069e0b2 = 0x28a;
  _DAT_0069e0d2 = 700;
  FUN_00431780();
  FUN_00430c60();
}
