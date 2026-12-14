// MATCH: exact
// Oracle function at virtual address 0x0047f1a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004037b0(int param_1,int param_2,int param_3,int param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0047f2a0(int param_1);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_0047f1a0(int param_1)

{
  struct {
    undefined4 address2;
    undefined4 address1;
    undefined4 uVar1;
  } f;
  
  FUN_0049d850(0x1e,0x16d,0x15e,0x12);
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x2271,&DAT_006dace0,0xff);
  f.address1 = (undefined4)&DAT_006dace0;
  f.uVar1 = FUN_004039a0((byte *)f.address1,0x1e,0x16d,6);
  DAT_006dd4f8 = 0xb;
  f.uVar1 = FUN_004037b0(FUN_0047f2a0((int)DAT_006dc7e0),f.uVar1,0x16d,6);
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x2272,&DAT_006dace0,0xff);
  f.address2 = (undefined4)&DAT_006dace0;
  FUN_004039a0((byte *)f.address2,f.uVar1,0x16d,6);
  if (param_1 != 0) {
    FUN_0044d6a0(0x1e,0x16d,0x212,0x12);
  }
}
