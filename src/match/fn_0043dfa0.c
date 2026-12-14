// MATCH: exact
// Oracle function at virtual address 0x0043dfa0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern char DAT_006b37d0;
extern char DAT_006b37e4;
extern short DAT_006b37f8;
extern short DAT_006b37fa;
extern int DAT_006be744;
extern char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_0071508c;
extern char DAT_007170b0;
extern char DAT_007170b4;
extern char DAT_007170b8;
extern char DAT_007170bc;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00406770(byte param_1);
int FUN_0043e1b0(void);
int FUN_0043e430(void);
int FUN_00449fb0(byte param_1);
int FUN_0046f4f0(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int sprintf();

void FUN_0043dfa0(void)

{
  struct {
    int address;
    int local_18;
    int *local_14;
    char local_10[12];
  } f;
  
  f.local_14 = DAT_00713cf0;
  LoadStringA(DAT_006f7348,0x1194,&DAT_006dace0,0xff);
  f.address = (int)&DAT_006dace0;
  FUN_00405b30(f.address,0x158,0x184,0,FUN_0043e1b0,FUN_0043e430);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (f.local_18 = 0; f.local_18 < 0x16; f.local_18 = f.local_18 + 1) {
    *f.local_14 = (int)*(short *)(&DAT_006b37d0 + f.local_18 * 2);
    f.local_14 = f.local_14 + 1;
  }
  for (f.local_18 = 0; f.local_18 < 10; f.local_18 = f.local_18 + 1) {
    sprintf(f.local_10,&DAT_007170b0,(int)*(short *)(&DAT_006b37d0 + f.local_18 * 2));
    FUN_0046f4f0(0x46,f.local_18 * 0x12 + 0x36,0x69,f.local_18 * 0x12 + 0x46,0,2,f.local_10,0);
  }
  for (f.local_18 = 0; f.local_18 < 10; f.local_18 = f.local_18 + 1) {
    sprintf(f.local_10,&DAT_007170b4,(int)*(short *)(&DAT_006b37e4 + f.local_18 * 2));
    FUN_0046f4f0(0xe6,f.local_18 * 0x12 + 0x36,0x109,f.local_18 * 0x12 + 0x46,0,2,f.local_10,0);
  }
  sprintf(f.local_10,&DAT_007170b8,(int)DAT_006b37f8);
  FUN_0046f4f0(0x46,0x129,0x6e,0x139,0,2,f.local_10,0);
  sprintf(f.local_10,&DAT_007170bc,(int)DAT_006b37fa);
  FUN_0046f4f0(0x46,0x14c,0x6e,0x15c,0,2,f.local_10,0);
  FUN_00406770(0);
}
