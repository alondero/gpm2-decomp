// MATCH: exact
// Oracle function at virtual address 0x0043f840. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_00717120;
extern unsigned char DAT_00717124;
extern unsigned char DAT_00717128;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00406770(byte param_1);
undefined * FUN_004087b0(int param_1);
int FUN_00412760(void);
int FUN_0043fa00(void);
int FUN_0043fad0(void);
int FUN_00449fb0(byte param_1);
int FUN_0046f4f0(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int sprintf();

void FUN_0043f840(void)

{
  struct {
    int ff;
    int local_6c;
    char local_68[100];
  } f;
  
  f.local_6c = 0;
  FUN_00412760();
  LoadStringA(DAT_006f7348,0x3b32,&DAT_006dace0,0xff);
  f.ff = (int)&DAT_006dace0;
  sprintf(f.local_68,f.ff,FUN_004087b0(DAT_0069c998));
  FUN_00405b30(f.local_68,0x158,0xca,8,FUN_0043fa00,FUN_0043fad0);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (; f.local_6c < 3; f.local_6c = f.local_6c + 1) {
    switch (f.local_6c) {
    case 0:
      sprintf(f.local_68,&DAT_00717120,*(undefined4 *)(&DAT_006adb24 + DAT_0069c998 * 0xae));
      break;
    case 1:
      sprintf(f.local_68,&DAT_00717124,*(undefined4 *)(&DAT_006adb38 + DAT_0069c998 * 0xae));
      break;
    case 2:
      sprintf(f.local_68,&DAT_00717128,*(undefined4 *)(&DAT_006adb3c + DAT_0069c998 * 0xae));
      break;
    }
    FUN_0046f4f0(0xa5,f.local_6c * 0x19 + 0x3c,0xf0,f.local_6c * 0x19 + 0x50,0,9,f.local_68,0);
  }
  FUN_00406770(0);
}
