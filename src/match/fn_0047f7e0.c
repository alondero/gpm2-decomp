// MATCH: exact
// Oracle function at virtual address 0x0047f7e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern short DAT_006dc7e0;
extern int DAT_0071760c;
extern char DAT_00718728;
extern char DAT_0071872c;
extern char DAT_00718730;
extern char DAT_00718734;
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_004508b0(void);
int FUN_0047df70(int param_1);
int FUN_0047e000(int param_1);
int FUN_0047f9b0(void);
int FUN_0047fef0(void);

void FUN_0047f7e0(void)

{
  struct {
    int row;
    int keys[18];
  } frame;
  
  frame.keys[0] = 0x31;
  frame.keys[1] = 0x71;
  frame.keys[2] = 0x32;
  frame.keys[3] = 0x77;
  frame.keys[4] = 0x33;
  frame.keys[5] = 0x65;
  frame.keys[6] = 0x34;
  frame.keys[7] = 0x72;
  frame.keys[8] = 0x35;
  frame.keys[9] = 0x74;
  frame.keys[10] = 0x36;
  frame.keys[0xb] = 0x79;
  frame.keys[0xc] = 0x37;
  frame.keys[0xd] = 0x75;
  frame.keys[0xe] = 0x38;
  frame.keys[0xf] = 0x69;
  frame.keys[0x10] = 0x39;
  frame.keys[0x11] = 0x6f;
  frame.row = 0;
  DAT_0069c998 = 0;
  FUN_0044e0e0(FUN_0047f9b0,FUN_0047fef0,FUN_0040bd00);
  FUN_0044e240(0,&DAT_00718728,0x23a,0x199,2,0x400d,1,1,0);
  FUN_0044e240(0,&DAT_0071872c,500,0x199,2,0x4027,1,0xd,0);
  if (DAT_0069c998 + 10 >= 0x16U) {
    FUN_0044fe20(DAT_0071760c + -1,0);
  }
  FUN_0044e240(0,&DAT_00718730,0x1ae,0x199,2,0x4025,1,0xf,0);
  if (DAT_0069c998 + -10 < 0) {
    FUN_0044fe20(DAT_0071760c + -1,0);
  }
  if ((FUN_0047df70((int)DAT_006dc7e0) != 0) || (FUN_0047e000((int)DAT_006dc7e0) != 0)) {
    FUN_0044e240(0,&DAT_00718734,0x23a,0x167,2,0x67,1,3,0);
  }
  FUN_004508b0();
  FUN_0044ead0(0);
}
