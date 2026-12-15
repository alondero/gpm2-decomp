// MATCH: exact
// Oracle function at virtual address 0x00456290. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0068040c;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069f16c;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_00456930(void);
int FUN_004569e0(void);
undefined4 FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);

void FUN_00456290(int param_1)

{
  struct {
    int cccc;
    int cc;
    int ss;
    int ff;
    int row;
    int keys[16];
  } frame;
  
  frame.row = 0;
  frame.keys[0] = 0x31;
  frame.keys[1] = 0x32;
  frame.keys[2] = 0x33;
  frame.keys[3] = 0x34;
  frame.keys[4] = 0x35;
  frame.keys[5] = 0x36;
  frame.keys[6] = 0x37;
  frame.keys[7] = 0x38;
  frame.keys[8] = 0x71;
  frame.keys[9] = 0x77;
  frame.keys[10] = 0x65;
  frame.keys[0xb] = 0x72;
  frame.keys[0xc] = 0x74;
  frame.keys[0xd] = 0x79;
  frame.keys[0xe] = 0x75;
  frame.keys[0xf] = 0x69;
  DAT_0069c99c = param_1;
  LoadStringA(DAT_006f7348,0x1a0e,&DAT_006dace0,0xff);
  frame.ff = (int)&DAT_006dace0;
  FUN_00405b30(frame.ff,0x140,0x180,0,FUN_00456930,FUN_004569e0);
  DAT_006be744 = DAT_006be744 + -8;
  LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
  frame.ss = (int)&DAT_006dace0;
  FUN_00405f00(0,frame.ss,0,0x156,2,0x6f,1,0,0x100);
  LoadStringA(DAT_006f7348,0x12f1,&DAT_006dace0,0xff);
  frame.cc = (int)&DAT_006dace0;
  FUN_00405f00(0,frame.cc,0,0x156,2,99,1,0,0x1000);
  LoadStringA(DAT_006f7348,0x1a0f,&DAT_006dace0,0xff);
  frame.cccc = (int)&DAT_006dace0;
  FUN_00405f00(0,frame.cccc,0,0x156,2,0x73,1,0,0x2000);
  for (; frame.row < 0x10; frame.row = frame.row + 1) {
    if ((&DAT_0069f16c)[DAT_006dc7e0 * 0xe78 + frame.row + DAT_0069c99c * 0x10] != '\x10') {
      FUN_00406630((&DAT_0069f16c)[DAT_006dc7e0 * 0xe78 + frame.row + DAT_0069c99c * 0x10],0x12,
                   frame.row * 0x12 + 0x32,DAT_006f734c + -0x24,0x12);
      *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = frame.keys[frame.row];
    }
  }
  DAT_0068040c = FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,0,2);
  FUN_00406770(0);
}
