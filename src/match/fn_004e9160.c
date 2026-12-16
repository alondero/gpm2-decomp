// MATCH: exact
// Oracle function at virtual address 0x004e9160. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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
extern int DAT_0069c99c;
extern unsigned char DAT_0069e0f0;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb5a;
extern unsigned int DAT_006b7430;
extern unsigned int DAT_006b7434;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern short DAT_00716120;
extern unsigned char DAT_0071b074;
extern unsigned char DAT_0071b078;
extern char s___2d__0071b06c[];
int FUN_004039a0();
int FUN_00403d00();
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int FUN_00414540(undefined4 param_1);
int sprintf();
int strcpy();

void FUN_004e9160(void)

{
  struct frame {
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int row;
    int index;
    int y;
    uint same_high;
    int x;
    uint high;
    char text[100];
    uint driver;
    int limit;
  } f;
  
  f.index = 0;
  f.row = 0;
  FUN_0040bd30(0x23);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x1bbc,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  sprintf(f.text,f.slot0,(int)DAT_00716120);
  FUN_0040d810(f.text,0x27,0x37,10,0,0);
  FUN_0040d810(f.text,0x25,0x35,0xe0,0,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  f.slot1 = &DAT_006dace0;
  FUN_004039a0(f.slot1,0xac,100,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  f.slot2 = &DAT_006dace0;
  FUN_004039a0(f.slot2,0x14f,100,0);
  LoadStringA(DAT_006f7348,0x1197,&DAT_006dace0,0xff);
  f.slot3 = &DAT_006dace0;
  FUN_004039a0(f.slot3,0x1b8,100,0);
  DAT_006dd4f8 = 0xb;
  f.limit = DAT_0069c99c <= DAT_0069c998 + 0x10 ? DAT_0069c99c : DAT_0069c998 + 0x10;
  for (f.index = DAT_0069c998; f.index < f.limit; f.index = f.index + 1) {
    f.driver = (uint)(ushort)(&DAT_006b7430)[f.index];
    f.high = (uint)(ushort)((&DAT_006b7430)[f.index] >> 0x10);
    f.x = 0xac;
    f.y = f.row * 0x10 + 0x74;
    if ((f.same_high == 0) || ((DAT_0069c998 + 0) == f.index)) {
      sprintf(f.text,s___2d__0071b06c,f.high + 1);
    }
    else {
      strcpy(f.text,&DAT_0071b074);
    }
    f.same_high = (uint)((uint)(ushort)((&DAT_006b7434)[f.index] >> 0x10) == f.high);
    if (((byte)(&DAT_006adb21)[f.driver * 0xae] < 0xe) &&
       ((&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[f.driver * 0xae] * 0xe78] == '\x01')) {
      DAT_006dd4f8 = 0xdc;
    }
    else {
      DAT_006dd4f8 = 0xb;
    }
    FUN_004039a0(f.text,f.x,f.y,0);
    FUN_004039a0(FUN_004087b0(f.driver),0xc3,f.y,0);
    if ((&DAT_006adb21)[f.driver * 0xae] == '\x0e') {
      LoadStringA(DAT_006f7348,0x22f9,&DAT_006dace0,0xff);
      f.slot4 = &DAT_006dace0;
      FUN_004039a0(f.slot4,0x14f,f.y,0);
    }
    else {
      FUN_004039a0(&DAT_0069e0f0 +
                   (uint)(byte)(&DAT_0069eb30)[(uint)(byte)(&DAT_006adb21)[f.driver * 0xae] * 0xe78]
                   * 0x14,0x14f,f.y,0);
    }
    sprintf(f.text,&DAT_0071b078,(uint)*(ushort *)(&DAT_006adb5a + f.driver * 0xae));
    FUN_004039a0(f.text,0x1c2,f.y,0);
    f.row = f.row + 1;
  }
  if (DAT_0069eb24 != 0) {
    f.driver = (uint)(ushort)DAT_006b7430;
    f.row = f.driver;
    FUN_00414540(f.driver);
    FUN_004091c0(0,0x48,0x8c,0x40,0x40,DAT_00713cf0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x2770,&DAT_006dace0,0xff);
    f.slot5 = &DAT_006dace0;
    FUN_00403d00(f.slot5,0x66,0xd2,3);
    FUN_00403d00(FUN_004087b0(f.driver),0x66,0xe6,0);
    f.driver = (uint)(ushort)DAT_006b7434;
    FUN_00414540(f.driver);
    FUN_004091c0(0,0x204,0x8c,0x40,0x40,DAT_00713cf0);
    DAT_006dd4f8 = 0xdc;
    if (*(unsigned short *)(&DAT_006adb5a + f.row * 0xae) == *(unsigned short *)(&DAT_006adb5a + f.driver * 0xae)) {
      LoadStringA(DAT_006f7348,0x277f,&DAT_006dace0,0xff);
      f.slot6 = &DAT_006dace0;
      FUN_00403d00(f.slot6,0x224,0xd2,3);
    }
    else {
      LoadStringA(DAT_006f7348,0x2771,&DAT_006dace0,0xff);
      f.slot7 = &DAT_006dace0;
      FUN_00403d00(f.slot7,0x224,0xd2,3);
    }
    FUN_00403d00(FUN_004087b0(f.driver),0x224,0xe6,0);
  }
}
