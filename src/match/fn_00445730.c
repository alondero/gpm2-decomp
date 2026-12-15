// MATCH: exact
// Oracle function at virtual address 0x00445730. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_007172c4;
extern unsigned char DAT_007172c8;
extern unsigned char DAT_007172cc;
extern char s_abort_edy_007172b8[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_004066f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00406770(byte param_1);
int FUN_00445980(void);
int FUN_00445e60(void);
int FUN_00450010(int param_1);

void FUN_00445730(void)

{
  struct {
    char *title_format;
    int loop;
    int top;
    int saved_type;
    int saved_control;
    int right;
    byte *out;
  } frame;
  
  frame.loop = 0;
  frame.top = 0x7d;
  frame.right = frame.top + 0xd2;
  frame.out = (byte *)DAT_00713cf0;
  DAT_0069c994 = 0;
  DAT_0069c998 = 0xffffffff;
  DAT_0069c99c = 0xffffffff;
  for (; frame.loop < 0x4e; frame.loop = frame.loop + 1) {
    *frame.out = (byte)(&DAT_006adb21)[frame.loop * 0xae];
    frame.out = frame.out + 1;
    *frame.out = (byte)(&DAT_006adb22)[frame.loop * 0xae];
    frame.out = frame.out + 1;
  }
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_abort_edy_007172b8,DAT_006dc704,0x3de0);
  LoadStringA(DAT_006f7348,0x1249,&DAT_006dace0,0xff);
  frame.title_format = &DAT_006dace0;
  FUN_00405b30(frame.title_format,0x260,0x168,0,FUN_00445980,FUN_00445e60);
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  DAT_0071508c = DAT_0071508c | 0x20;
  frame.saved_control = DAT_006e8eec;
  frame.saved_type = DAT_006be744;
  DAT_006be744 = 0;
  DAT_006e8eec = DAT_006be744;
  FUN_00405f00(0,&DAT_007172c4,0x23a,0x199,2,0x400d,1,1,0);
  FUN_00405f00(0,&DAT_007172c8,500,0x199,2,0x401b,1,3,0);
  FUN_00405f00(0,&DAT_007172cc,0x1ae,0x199,2,0x61,1,5,0);
  DAT_006e8eec = frame.saved_control;
  DAT_006be744 = frame.saved_type;
  DAT_0069c998 = 0;
  DAT_0069c99c = 0;
  FUN_004066f0(1,0xbe,frame.top,0x145,frame.right);
  FUN_004066f0(2,0x14a,frame.top,0x1d1,frame.right);
  FUN_004066f0(3,0x1d6,frame.top,0x24a,frame.right);
  FUN_00450010(2);
  FUN_00406770(0);
}
