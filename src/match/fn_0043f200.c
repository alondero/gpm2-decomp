// MATCH: exact
// Oracle function at virtual address 0x0043f200. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0069c998;
extern unsigned char DAT_006adb40;
extern unsigned char DAT_006adb42;
extern unsigned char DAT_006adb44;
extern unsigned char DAT_006adb46;
extern unsigned char DAT_006adb48;
extern unsigned char DAT_006adb4a;
extern unsigned char DAT_006adb84;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern unsigned char DAT_00717100;
extern unsigned char DAT_00717104;
extern unsigned char DAT_00717108;
extern unsigned char DAT_0071710c;
extern unsigned char DAT_00717110;
extern unsigned char DAT_00717114;
extern unsigned char DAT_00717118;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00406770(byte param_1);
undefined * FUN_004087b0(int param_1);
int FUN_00412760(void);
int FUN_0043f4c0(void);
int FUN_0043f590(void);
int FUN_00449fb0(byte param_1);
int FUN_0046f4f0(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int sprintf();

void FUN_0043f200(void)

{
  char pp [100];
  int mm;
  char *jj;
  
  mm = 0;
  FUN_00412760();
  LoadStringA(DAT_006f7348,0x3b32,&DAT_006dace0,0xff);
  jj = &DAT_006dace0;
  sprintf(pp,jj,FUN_004087b0(DAT_0069c998));
  FUN_00405b30(pp,0x158,0x12e,8,FUN_0043f4c0,FUN_0043f590);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (; mm < 7; mm = mm + 1) {
    switch(mm) {
    case 0:
      sprintf(pp,&DAT_00717100,(uint)*(ushort *)(&DAT_006adb40 + (&DAT_0069c998)[0] * 0xae));
      break;
    case 1:
      sprintf(pp,&DAT_00717104,(uint)*(ushort *)(&DAT_006adb42 + DAT_0069c998 * 0xae));
      break;
    case 2:
      sprintf(pp,&DAT_00717108,(uint)*(ushort *)(&DAT_006adb44 + DAT_0069c998 * 0xae));
      break;
    case 3:
      sprintf(pp,&DAT_0071710c,(uint)*(ushort *)(&DAT_006adb46 + DAT_0069c998 * 0xae));
      break;
    case 4:
      sprintf(pp,&DAT_00717110,(uint)*(ushort *)(&DAT_006adb48 + DAT_0069c998 * 0xae));
      break;
    case 5:
      sprintf(pp,&DAT_00717114,(uint)*(ushort *)(&DAT_006adb4a + DAT_0069c998 * 0xae));
      break;
    case 6:
      sprintf(pp,&DAT_00717118,(uint)(byte)(&DAT_006adb84)[DAT_0069c998 * 0xae]);
      break;
    }
    FUN_0046f4f0(0xa5,mm * 0x19 + 0x3c,0xf0,mm * 0x19 + 0x50,0,4,pp,0);
  }
  FUN_00406770(0);
}
