// MATCH: exact
// Oracle function at virtual address 0x00453760. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern int DAT_0069c998;
extern char DAT_0069eb35;
extern unsigned char DAT_0069eb38;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e8b04;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00452cb0(void);
int FUN_00452f10(uint param_1,int param_2);
int FUN_004c0fd0(int param_1,int param_2);
int FUN_004c3df0(void);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
int FUN_00504890();

void FUN_00453760(void)

{
  struct {
    int cache2;
    int cache1;
    int saved;
  } f;

  switch (DAT_00715090) {
  case 1:
    FUN_00406e20(4);
    FUN_00452cb0();
    break;
  case 0:
    FUN_00406e20(0);
    FUN_004de2e0((int)DAT_006dc7e0,0,0xe,6,DAT_006e8b04,0xffffffff);
    LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
    f.cache1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x2227,&DAT_006dace0,0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c,f.cache2,f.cache1,0);
    if (DAT_00645d02 == 10) {
      FUN_004c0fd0((int)DAT_006dc7e0,DAT_006e8b04);
      FUN_004c3df0();
      FUN_00504890((int)DAT_006dc7e0,5,DAT_006e8b04);
    }
    else {
      (&DAT_0069eb38)[DAT_006dc7e0 * 0xe78] = (undefined1)DAT_006e8b04;
      DAT_0069c998 = (int)DAT_006dc7e0;
      DAT_006e8b04 = (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78];
      FUN_0044ead0(0);
      FUN_00504890((int)DAT_006dc7e0,9,(&DAT_0069eb38)[DAT_006dc7e0 * 0xe78]);
    }
    break;
  default:
    f.saved = DAT_006e8b04;
    DAT_006e8b04 = DAT_00715090 - 2;
    FUN_00452f10(f.saved,1);
    FUN_00452f10(DAT_006e8b04,1);
    break;
  }
}
