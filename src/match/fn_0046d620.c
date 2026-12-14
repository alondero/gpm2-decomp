// MATCH: exact
// Oracle function at virtual address 0x0046d620. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_007176e0;
extern unsigned char DAT_00717c98;
extern unsigned char DAT_00717c9c;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_0046d880(void);
int FUN_0046d8f0(void);

void FUN_0046d620(void)

{
  struct {
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int mode;
  } f;

  f.mode = 0;
  LoadStringA(DAT_006f7348,0x2713,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_00405b30(f.cache1,(((uint)f.mode >= 1 ? -1 : 0) & 0x20) + 0xe1,0x120,0,FUN_0046d880,FUN_0046d8f0);
  LoadStringA(DAT_006f7348,0x11de,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache2,0,0,2,99,1,0,0x4100);
  LoadStringA(DAT_006f7348,0x2714,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache3,0,0x28,f.mode + 5,0x31,0,0,0x200);
  LoadStringA(DAT_006f7348,0x2715,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache4,0,0x50,f.mode + 5,0x32,0,0,0x200);
  LoadStringA(DAT_006f7348,0x2716,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache5,0,0x78,f.mode + 5,0x33,0,0,0x200);
  LoadStringA(DAT_006f7348,0x2717,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache6,0,0xa0,f.mode + 5,0x33,0,0,0x200);
  if (DAT_00645d02 == 5) {
    FUN_00405f00(0,&DAT_00717c98,0x14,200,1,0,0,((DAT_007176e0 != 0 ? -1 : 0) & 2) + 0xb,0x8000);
  }
  else {
    FUN_00405f00(0,&DAT_00717c9c,0x14,200,1,0,0,((DAT_007176e0 != 0 ? -1 : 0) & 2) + 0x59,0x8000);
  }
  FUN_00406770(0);
}
