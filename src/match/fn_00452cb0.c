// MATCH: exact
// Oracle function at virtual address 0x00452cb0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006e5768;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
extern unsigned int _DAT_006e5730;
extern unsigned int _DAT_006e5770;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_00452e80(void);
int FUN_00453250(void);


void FUN_00452cb0(void)

{
  struct {
    char *thirdtext;
    char *secondtext;
    char *firsttext;
    int loop;
    int keys[16];
  } frame;
  
  frame.loop = 0;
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
  LoadStringA(DAT_006f7348,0x221f,&DAT_006dace0,0xff);
  frame.firsttext = &DAT_006dace0;
  FUN_00405b30(frame.firsttext,0x140,0x180,0,FUN_00452e80,FUN_00453250);
  LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
  frame.secondtext = &DAT_006dace0;
  FUN_00405f00(0,frame.secondtext,0x50,0x1a9,2,0x6f,1,0,0x4100);
  LoadStringA(DAT_006f7348,0x1ef1,&DAT_006dace0,0xff);
  frame.thirdtext = &DAT_006dace0;
  FUN_00405f00(0,frame.thirdtext,0x9a,0x1a9,4,100,7,0,0x5000);
  DAT_006e5768 = DAT_006e5768 + 2;
  _DAT_006e5770 = _DAT_006e5770 + 2;
  DAT_006e5728 = DAT_006e5728 + 2;
  _DAT_006e5730 = _DAT_006e5730 + 2;
  for (; frame.loop < 0x10; frame.loop = frame.loop + 1) {
    FUN_00406630(frame.loop,0x12,frame.loop * 0x12 + 0x32,DAT_006f734c + -0x24,0x10);
    *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = frame.keys[frame.loop];
  }
  FUN_00406770(0);
}
