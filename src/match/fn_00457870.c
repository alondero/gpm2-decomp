// MATCH: exact
// Oracle function at virtual address 0x00457870. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00409670(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_0040bd30(char param_1);
int FUN_00454370(int param_1);
int FUN_004548b0(int param_1,int param_2);
int FUN_00454a30(int param_1,int param_2,int param_3);
int FUN_00454f30(int param_1);
int FUN_004654a0(void);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);

void FUN_00457870(void)

{
  struct frame {
    int ccccc;
    int cccc;
    int cc;
    int ss;
    int ff;
    int vv;
    int hidden_10;
    int local_10;
    int ybase;
    int hidden_4;
  } f;
  
  f.hidden_10 = 0x1e240;
  f.hidden_4 = 0x19;
  f.ybase = -0x91;
  FUN_0040bd30(0xb);
  FUN_004654a0();
  FUN_004548b0(0xffffffff,0);
  FUN_00454a30(0,6,0);
  if (DAT_00645d02 == 6) {
    for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
      if (f.local_10 + 0xb != 0x10) {
        FUN_00409670(f.local_10 * 2 + 1,*(undefined4 *)(&DAT_00692f74 + (f.local_10 + 5) * 0x40),
                     *(undefined4 *)(&DAT_00692f78 + (f.local_10 + 5) * 0x40),0x3c,0x2c,DAT_006e8ed0,
                     0x700);
      }
    }
  }
  for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
    FUN_00454f30(f.local_10 + 0xb);
  }
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x19f0,&DAT_006dace0,0xff);
  f.vv = (int)&DAT_006dace0;
  FUN_004039a0(f.vv,0xf,0x60,0);
  LoadStringA(DAT_006f7348,0x19f1,&DAT_006dace0,0xff);
  f.ff = (int)&DAT_006dace0;
  FUN_00403d00(f.ff,0x5a,f.ybase + 0xf0,0);
  LoadStringA(DAT_006f7348,0x19f2,&DAT_006dace0,0xff);
  f.ss = (int)&DAT_006dace0;
  FUN_00403d00(f.ss,0x5a,f.ybase + 0x12a,0);
  LoadStringA(DAT_006f7348,0x19f3,&DAT_006dace0,0xff);
  f.cc = (int)&DAT_006dace0;
  FUN_00403d00(f.cc,0x5a,f.ybase + 0x14a,0);
  LoadStringA(DAT_006f7348,0x19f4,&DAT_006dace0,0xff);
  f.cccc = (int)&DAT_006dace0;
  FUN_004039a0(f.cccc,0xf,f.ybase + 0x102,0);
  LoadStringA(DAT_006f7348,0x19f5,&DAT_006dace0,0xff);
  f.ccccc = (int)&DAT_006dace0;
  FUN_004039a0(f.ccccc,0xf,f.ybase + 0x110,0);
  FUN_004091c0(0,0x34,0x6f,5,0x2c,DAT_006e8ed0 + 0xe2e0);
  FUN_00476150(0x32,0xac,0x50,8,0x50,100,4);
  if (DAT_00645d02 != 6) {
    FUN_00454370(0);
  }
}
