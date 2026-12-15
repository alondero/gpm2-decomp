// MATCH: exact
// Oracle function at virtual address 0x00480090. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern char DAT_00645fca;
extern char DAT_00661100;
extern char DAT_0066d260;
extern short DAT_0066d26a;
extern char DAT_0066d3b6;
extern short DAT_0066d3bc;
extern char DAT_0066d3d0;
extern char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern short DAT_0067d82e;
extern short DAT_0067d830;
extern short DAT_0067db2c;
extern int DAT_0069c994;
extern short DAT_0069eb24;
extern char DAT_0069eb3b;
extern unsigned char DAT_006ac4d2;
extern short DAT_006dc7e0;
extern short _DAT_0066de62;
int FUN_0045c0a0(int param_1);
int FUN_00486220(void);
int FUN_00487180(void);
int FUN_00488930(int param_1);
int FUN_00489800(void);
int FUN_004952d0(int param_1);
int FUN_004a1f20(int param_1,int param_2);
int FUN_00507f90(undefined4 param_1);
int FUN_0050add0(int param_1);
int FUN_0050bbd0(undefined4 param_1,int param_2);
int FUN_0050bd90(void);
int FUN_0050be40(undefined4 param_1);
int FUN_0051dff0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00523130(void);
int FUN_00523150(void);
int FUN_0052bc30(void);
int FUN_005329d0(int param_1,int param_2,int param_3,uint param_4,uint param_5);
int rand();


void FUN_00480090(void)

{
  struct {
    int loop;
    int mode;
  } frame;
  
  frame.mode = DAT_0069c994;
  FUN_0045c0a0(1);
  if (((frame.mode == 2) || (frame.mode == 8)) || (frame.mode == 4)) {
    FUN_0050bd90();
    FUN_0050be40((int)DAT_006dc7e0);
    FUN_0052bc30();
    FUN_0051dff0(0,0,0,0);
    DAT_0066d3bc = 0;
    _DAT_0066de62 = 0;
    DAT_0066d3d0 = 0x14;
    DAT_0066d260 = 0;
    DAT_0067d82e = 0;
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) && ((DAT_0066e508 & 8) == 0)) {
    }
    else {
      if ((((rand() * 3) / 0x7fff == 0) && (DAT_006ac4d2 == '\x01')) &&
         ((DAT_0069eb24 < 3 || (10 < DAT_0069eb24)))) {
        if ((rand() * 3) / 0x7fff == 0) {
          DAT_0066d3b6 = '\x02';
        }
        else {
          DAT_0066d3b6 = '\x01';
        }
      }
      else {
        if ((rand() * 5) / 0x7fff != 1) {
          DAT_0066d3b6 = '\0';
        }
        else {
          if ((rand() * 3) / 0x7fff == 1) {
            DAT_0066d3b6 = '\x02';
          }
          else {
            DAT_0066d3b6 = '\x01';
          }
        }
      }
      DAT_00645fca = DAT_0066d3b6;
    }
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
      FUN_005329d0(1,0,0x66,(int)DAT_0066d3b6,(int)DAT_00645fca);
      FUN_00507f90(0x5dc);
    }
    FUN_00488930(0);
    if ((frame.mode == 4) || (frame.mode == 8)) {
      DAT_0066dc37 = 1;
      for (frame.loop = 0; frame.loop < 0x27; frame.loop = frame.loop + 1) {
        if (((byte)(&DAT_0069eb3b)[*(short *)(frame.loop * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')
           || ('d' < *(char *)(frame.loop * 0x606 + 0x7e + DAT_00638ba8))) {
          *(undefined1 *)(frame.loop * 0x606 + 0x7e + DAT_00638ba8) = 7;
        }
        FUN_004952d0(frame.loop);
      }
    }
  }
  else {
    FUN_00489800();
  }
  DAT_0066d26a = 0;
  DAT_0067d830 = DAT_0066d26a;
  FUN_00486220();
  if ((DAT_0066e508 & 8) != 0) {
    FUN_00487180();
  }
  DAT_0067db2c = 0;
  DAT_0067db2c = FUN_0050bbd0((int)DAT_00638cf0,0);
  DAT_00645d00 = FUN_004a1f20((int)DAT_0067db2c,(int)DAT_00638cf0);
  DAT_00661100 = 9;
  if (frame.mode == 8) {
  }
  else {
    if ((DAT_0066e508 & 8) != 0) {
      FUN_00523130();
    }
    else {
      FUN_00523150();
      if (frame.mode == 1) {
        FUN_0050add0(1);
      }
      else {
        FUN_0050add0(0);
      }
    }
  }
}
