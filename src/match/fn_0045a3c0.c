// MATCH: exact
// Oracle function at virtual address 0x0045a3c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_006909e0;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern int DAT_007176c8[];
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_00407420(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);
int FUN_0045a680(void);
int FUN_0045ad50(void);

void FUN_0045a3c0(void)

{
  struct {
    int cc;
    int ss;
    int ff;
    int scan;
    int second;
  } frame;
  
  frame.second = 0;
  FUN_00405b30((&PTR_s_Electrical_System_0071d330)[DAT_0069c99c],0x140,0x180,0,FUN_0045a680,
               FUN_0045ad50);
  DAT_006be744 = DAT_006be744 + -8;
  LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
  frame.ff = (int)&DAT_006dace0;
  FUN_00405f00(0,frame.ff,0,0x156,2,0x6f,1,0,0x100);
  LoadStringA(DAT_006f7348,0x12f1,&DAT_006dace0,0xff);
  frame.ss = (int)&DAT_006dace0;
  FUN_00405f00(0,frame.ss,0,0x156,2,99,1,0,0x1000);
  LoadStringA(DAT_006f7348,0x1ef3,&DAT_006dace0,0xff);
  frame.cc = (int)&DAT_006dace0;
  FUN_00405f00(0,frame.cc,0,0x156,2,0x6c,1,0,0x2000);
  DAT_006909e0 = FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,0,2);
  for (frame.scan = 0; frame.scan < 0x10; frame.scan++) {
    if ((byte)(&DAT_0069f16c)[DAT_0069c99c * 0x10 + DAT_0069c994 * 0xe78 + frame.scan] == DAT_006909e0) {
      break;
    }
  }
  DAT_006909e0 = frame.scan;
  for (; frame.second < 0x10; frame.second = frame.second + 1) {
    if ((*(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + frame.second) * 6) >= 0) &&
       ((&DAT_0069f16c)[((DAT_006dc7e0 * 0x39e) * 4 + frame.second) + DAT_0069c99c * 0x10] != '')) {
      FUN_00407420((&DAT_0069f16c)[((DAT_006dc7e0 * 0x39e) * 4 + frame.second) + DAT_0069c99c * 0x10],
                   ((frame.second & 3) * 0x45 + 0xb6) - DAT_006e8eec,
                   DAT_007176c8[frame.second >> 2] - DAT_006be744,0x42,0x44);
    }
    else {
    }
  }
  DAT_0068040c = FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,0,2);
  FUN_00406770(0);
}
