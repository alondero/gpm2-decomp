// MATCH: exact
// Oracle function at virtual address 0x00429910. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef memcpy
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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0057b2ee;
extern char DAT_00690a10;
extern char DAT_00690a42;
extern char DAT_00690a74;
extern char DAT_00690aa6;
extern char DAT_00690ad8;
extern char DAT_00690b0a;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069d250;
extern char DAT_0069dc50;
extern char DAT_0069eb30;
extern char DAT_0069eee4;
extern char DAT_0069eee6;
extern char DAT_0069eeea;
extern char DAT_0069eeec;
extern char DAT_0069eef0;
extern char DAT_0069eef4;
extern char DAT_0069eef5;
extern char DAT_006ac4f0;
extern char DAT_006aceb0;
extern char DAT_006ad160;
extern char DAT_006adb20;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
extern char DAT_006b3d40;
extern int DAT_006b7420;
extern char DAT_006b7574;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_00413200(void);
int FUN_00424860(void);
int FUN_00427330(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5, undefined4 param_6,undefined4 param_7);
int FUN_0042b430(void);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int atoi();
int atol();
int memcpy();
int strcpy();

void FUN_00429910(void)

{
  struct {
    unsigned char local_ec;
    unsigned char local_eb;
    unsigned char local_ea [52];
    unsigned char local_b6 [2];
    unsigned char local_b4;
    unsigned char local_b3;
    unsigned char local_b2 [174];
    int local_8;
  } frame;
  
  if (DAT_006e9328 == '\b') {
    frame.local_8 = FUN_00427330(DAT_0069c994,(int)DAT_006dc7e0,DAT_0069c99c,
                                 atol(&DAT_00690a10 + 0x32),atoi(&DAT_00690a10 + 0x64),
                                 atol(&DAT_00690a10 + 0x96),atol(&DAT_00690a10 + 0xc8));
    if (DAT_0057b2ee != 0) {
      memcpy(frame.local_b2,&DAT_006adb20 + DAT_0069c994 * 0xae,0xae);
      frame.local_b4 = (unsigned char)DAT_0069c994;
      frame.local_b3 = 0;
      FUN_00506c40(0x4b,0,0xfb,0,&frame.local_b4,0xb0);
      if (frame.local_8 != -1) {
        frame.local_b4 = (unsigned char)frame.local_8;
        memcpy(frame.local_b2,&DAT_006adb20 + frame.local_8 * 0xae,0xae);
        FUN_00506c40(0x4b,0,0xfb,0,&frame.local_b4,0xb0);
      }
      FUN_0042b430();
    }
    DAT_0069c994 = (int)DAT_006dc7e0;
    DAT_006e8b04 = DAT_0069c994;
    FUN_00413200();
  }
  else {
    *(long *)(&DAT_0069eee6 + (DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78) =
      atol(&DAT_00690a10 + 0x64);
    (&DAT_0069eeea)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] =
      (byte)atoi(&DAT_00690a10 + 0x96);
    *(long *)(&DAT_0069eeec + (DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78) =
      atol(&DAT_00690a10 + 0xc8);
    *(long *)(&DAT_0069eef0 + (DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78) =
      atol(&DAT_00690a10 + 0xfa);
    (&DAT_0069eee4)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] = (unsigned char)DAT_0069c994;
    (&DAT_0069eef4)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] = DAT_006b7574;
    switch(DAT_006e9328) {
    case '\x04':
      (&DAT_0069eef5)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] =
           (&DAT_006b3d40)[DAT_0069c994 * 0x4c];
      strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 + -4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
             &DAT_006b10e0 + DAT_0069c994 * 0x14);
      break;
    case '\x05':
      (&DAT_0069eef5)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] =
           (&DAT_006ac4f0)[DAT_0069c994 * 0x4c];
      strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 + -4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
             &DAT_006aceb0 + DAT_0069c994 * 0x14);
      break;
    case '\x06':
      (&DAT_0069eef5)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] =
           (&DAT_006ad160)[DAT_0069c994 * 0x4c];
      strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 + -4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
             &DAT_0069dc50 + DAT_0069c994 * 0x14);
      break;
    case '\a':
      (&DAT_0069eef5)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78] =
           (&DAT_0069d250)[DAT_0069c994 * 0x4e];
      strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 + -4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
             &DAT_006b30e0 + DAT_0069c994 * 0x14);
      break;
    }
    if (DAT_0057b2ee != 0) {
      memcpy(frame.local_ea,(char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 + -4) * 0x34 + (int)&DAT_0069eb30 + 0x3b4),0x34);
      frame.local_ec = (unsigned char)DAT_006dc7e0;
      frame.local_eb = DAT_006e9328 + -4;
      FUN_00506c40(0x48,0,0xfb,0,&frame.local_ec,0x36);
    }
    DAT_006b7420 = (int)DAT_006e9328;
    DAT_0069c994 = (int)DAT_006dc7e0;
    FUN_00424860();
  }
}
