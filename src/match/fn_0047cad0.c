// MATCH: exact
// Oracle function at virtual address 0x0047cad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069ee10;
extern char DAT_0069ee24;
extern char DAT_0069ee74;
extern char DAT_0069ee88;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00718698;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);

void FUN_0047cad0(int param_1)

{
  struct {
    int tt;
    int ww;
    int gg;
    int jj;
    uint mm;
    int pp;
  } s;
  
  s.pp = 0;
  for (s.gg = 0; s.gg < 0x14; s.gg = s.gg + 1) {
    if ((byte)(&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + s.gg] < 0x1a) {
      s.mm = (uint)DAT_0069cf0c - (int)DAT_0069eb24;
      if ((int)(uint)(byte)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + s.gg] > (int)s.mm) {
      }
      else {
        s.mm = (uint)(byte)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + s.gg];
      }
      s.pp = ((uint *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78))[s.gg] /
                (uint)(byte)(&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + s.gg] * s.mm + s.pp;
    }
  }
  if (param_1 != 0) {
    FUN_0049d850(0x14,0x19a,0x15e,0x20);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x18cf,&DAT_006dace0,0xff);
  s.ww = (int)&DAT_006dace0;
  s.jj = FUN_004039a0(s.ww,0x14,0x19a,0);
  DAT_006dd4f8 = 0xb;
  s.jj = FUN_004a61e0(&DAT_00718698,s.pp,s.jj + 4,0x19a,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x18d0,&DAT_006dace0,0xff);
  s.tt = (int)&DAT_006dace0;
  FUN_004039a0(s.tt,0x14,0x1aa,0);
  if (param_1 != 0) {
    FUN_0044d6a0(0x14,0x19a,0x15e,0x20);
  }
}
