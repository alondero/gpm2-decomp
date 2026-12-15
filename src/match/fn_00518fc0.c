// MATCH: exact
// Oracle function at virtual address 0x00518fc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0066d3e1;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069ec0e;
extern char DAT_0069ec0f;
extern char DAT_006ba645;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_006f7390;
extern int DAT_00717610;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040b0a0(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_005270f0(void);

void FUN_00518fc0(void)

{
  struct {
    int ff;
    int vv;
    int bit;
    int state;
  } frame;
  
  frame.state = -1;
  switch (DAT_00717610) {
  case 0:
    break;
  case 1:
    (&DAT_0066d3e1)[DAT_006dc7e0 * 10] = (undefined1)DAT_0069c994;
    (&DAT_0069ec0f)[DAT_006dc7e0 * 0xe78] = 0;
    (&DAT_0069ec0e)[DAT_006dc7e0 * 0xe78]++;
    DAT_006ba645 = 1;
    FUN_005270f0();
    break;
  case 2:
    FUN_0040b0a0();
    break;
  default:
    frame.bit = DAT_00717610 + -3;
    if (((DAT_0069c994 & 1 << frame.bit) == 0) && (DAT_0069c998 < 2)) {
      frame.state = 1;
      DAT_0069c998 = DAT_0069c998 + 1;
    }
    else if ((DAT_0069c994 & 1 << frame.bit) != 0) {
      frame.state = 0;
      DAT_0069c998 = DAT_0069c998 + -1;
    }
    if (frame.state == -1) {
      LoadStringA(DAT_006f7348,0x1d9c,&DAT_006e8a00,0xff);
      frame.vv = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1d9d,&DAT_006dace0,0xff);
      frame.ff = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,frame.ff,frame.vv,0);
    }
    else {
      DAT_0069c994 = DAT_0069c994 ^ 1 << frame.bit;
      FUN_0049d850(200,frame.bit * 0x19 + 0x96,0x14,0x14);
      FUN_004091c0(frame.state,200,frame.bit * 0x19 + 0x96,0x14,0x14,&DAT_006f7390);
      FUN_0044d6a0(200,frame.bit * 0x19 + 0x96,0x14,0x14);
    }
    break;
  }
}
