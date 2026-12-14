// MATCH: exact
// Oracle function at virtual address 0x0041dcd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00403830();
undefined4 FUN_0041ddc0(undefined4 param_1,int param_2);
int FUN_0041de80(undefined4 param_1,int param_2);
int FUN_0041e0c0(undefined4 param_1,int param_2);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_0041dcd0(byte param_1)

{
  struct {
    int first;
    int width;
    undefined4 text;
  } f;
  
  f.first = FUN_0041ddc0((int)DAT_006e9328,DAT_006e8b04);
  f.width = 0xf4;
  FUN_0049d850(0x6e,0xe9,0x19,0x11);
  FUN_0049d850(f.width,0xe9,0x13a - f.width,0x11);
  DAT_006dd4f8 = 0xb;
  f.text = FUN_0041de80((int)DAT_006dc7e0,(int)DAT_006e9328);
  FUN_004037b0(f.text,0x6e,0xec,0);
  FUN_00403830(f.first + FUN_0041e0c0((int)DAT_006dc7e0,(int)DAT_006e9328),f.width,0xec,0);
  if ((param_1 & 2) == 2) {
    FUN_0044d670(0x6e,0xef,0x126,0xfa);
  }
}
