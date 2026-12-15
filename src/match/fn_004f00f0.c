// MATCH: exact
// Oracle function at virtual address 0x004f00f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f9c;
extern char DAT_0069c874;
extern char DAT_0069eb3b;
extern char DAT_0069eb3c;
extern char DAT_0069eb3f;
extern char DAT_0069eb40;
extern char DAT_006bec10;
extern char DAT_006bec2e;
extern char DAT_006bec30;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071b2a8;
extern char DAT_0071b2ac;
extern char DAT_0071b2b0;
extern unsigned char *PTR_DAT_0071ce00;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1,undefined4 param_2,undefined4 param_3);
int sprintf();

void FUN_004f00f0(void)

{
  struct {
    char *format7;
    char *format6;
    char *format5;
    char *format4;
    char *format3;
    char *format2;
    char *format1;
    int inner_loop;
    int team;
    int y;
    int outer_loop;
    int x;
    char text[36];
    int final_y;
    int final_x;
    int count;
  } frame;
  
  frame.team = 0;
  FUN_0040bd30(0x1b);
  FUN_00429f90();
  LoadStringA(DAT_006f7348,0x3af6,&DAT_006dace0,0xff);
  frame.format1 = &DAT_006dace0;
  frame.x = FUN_00406de0(frame.format1,0x1e,0x35,4,0xb) + 10;
  LoadStringA(DAT_006f7348,0x1a31,&DAT_006dace0,0xff);
  frame.format2 = &DAT_006dace0;
  FUN_00406de0(frame.format2,frame.x,0x35,6,0xb);
  frame.y = 0x43;
  LoadStringA(DAT_006f7348,0x1a2d,&DAT_006dace0,0xff);
  frame.format3 = &DAT_006dace0;
  FUN_00406de0(frame.format3,0xe4,frame.y,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a2e,&DAT_006dace0,0xff);
  frame.format4 = &DAT_006dace0;
  sprintf(frame.text,frame.format4,(uint)(byte)DAT_0069c874);
  FUN_00406de0(frame.text,0x140,frame.y,0,0xdc);
  LoadStringA(DAT_006f7348,0x22e5,&DAT_006dace0,0xff);
  frame.format5 = &DAT_006dace0;
  FUN_00406de0(frame.format5,0x140,frame.y + 0xc,0,0xdc);
  frame.x = 0x18b;
  LoadStringA(DAT_006f7348,0x1a2f,&DAT_006dace0,0xff);
  frame.format6 = &DAT_006dace0;
  FUN_00406de0(frame.format6,frame.x,frame.y,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a30,&DAT_006dace0,0xff);
  frame.format7 = &DAT_006dace0;
  FUN_00406de0(frame.format7,frame.x,frame.y + 0xc,0,0xdc);
  frame.y = frame.y + 0x18;
  for (frame.outer_loop = 0; frame.outer_loop < 5; frame.outer_loop = frame.outer_loop + 1) {
    frame.team = *(int *)(&DAT_00692f9c + (frame.outer_loop + 2) * 0x40);
    if ((byte)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] == frame.team) {
      DAT_006dd4f8 = 100;
    }
    else {
      DAT_006dd4f8 = 0xb;
    }
    FUN_00406de0((&PTR_DAT_0071ce00)[*(short *)(&DAT_006bec2e + frame.team * 0x24)],0xe4,frame.y,0,
                 (int)DAT_006dd4f8);
    if ((byte)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] == frame.team) {
      sprintf(frame.text,&DAT_0071b2a8,*(int *)(&DAT_0069eb40 + DAT_006dc7e0 * 0xe78));
    }
    else {
      sprintf(frame.text,&DAT_0071b2ac,*(int *)(&DAT_006bec30 + frame.team * 0x24));
    }
    FUN_00406de0(frame.text,0x14f,frame.y,0,(int)DAT_006dd4f8);
    frame.count = 0;
    for (frame.inner_loop = 0; frame.inner_loop < 0xd; frame.inner_loop = frame.inner_loop + 1) {
      if (((byte)(&DAT_0069eb3b)[frame.inner_loop * 0xe78] != 2) &&
          ((byte)(&DAT_0069eb3c)[frame.inner_loop * 0xe78] == frame.team)) {
        frame.count = frame.count + 1;
      }
    }
    sprintf(frame.text,&DAT_0071b2b0,frame.count);
    FUN_00406de0(frame.text,0x195,frame.y,0,(int)DAT_006dd4f8);
    frame.y = frame.y + 0x26;
  }
  frame.final_y = 0xcb;
  frame.final_x = 0x171;
  if ((byte)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] != 5) {
    FUN_004f05b0((uint)(byte)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78],
                 &DAT_006bec10 + (uint)(byte)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] * 0x24,
                 (uint)(byte)(&DAT_0069eb3f)[DAT_006dc7e0 * 0xe78]);
  }
  else {
    FUN_004f05b0(-1,0,0);
  }
}
