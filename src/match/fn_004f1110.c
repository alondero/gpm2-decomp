// MATCH: exact
// Oracle function at virtual address 0x004f1110. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned char DAT_0069c874;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069df02;
extern char DAT_0069e890;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb4b;
extern char DAT_0069eb4c;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern signed char DAT_006dd4f8;
extern char DAT_006e8b10;
extern char DAT_006e8b2e;
extern char DAT_006e8b30;
extern int DAT_006f7348;
extern char DAT_0071b2b8;
extern char DAT_0071b2bc;
extern char DAT_0071b2c0;
extern unsigned char *PTR_DAT_0071ce00;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1,undefined4 param_2,undefined4 param_3);
int FUN_004f16f0(int param_1);
int sprintf();

void FUN_004f1110(void)

{
  struct frame {
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int scan;
    int driver;
    int outer;
    int y;
    int x;
    int helper;
    char local_4c [68];
    int count;
  } f;
  
  f.outer = 0;
  f.y = 0x43;
  FUN_0040bd30(0x26);
  FUN_00429f90();
  LoadStringA(DAT_006f7348,0x3af6,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  f.x = FUN_00406de0(f.slot0,0x1e,0x35,4,0xb) + 10;
  LoadStringA(DAT_006f7348,0x1a32,&DAT_006dace0,0xff);
  f.slot1 = &DAT_006dace0;
  FUN_00406de0(f.slot1,f.x,0x35,6,0xb);
  LoadStringA(DAT_006f7348,0x1a2d,&DAT_006dace0,0xff);
  f.slot2 = &DAT_006dace0;
  FUN_00406de0(f.slot2,0xe4,f.y,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a2e,&DAT_006dace0,0xff);
  f.slot3 = &DAT_006dace0;
  sprintf(f.local_4c,f.slot3,(uint)DAT_0069c874);
  FUN_00406de0(f.local_4c,0x140,f.y,0,0xdc);
  f.x = 0x18b;
  LoadStringA(DAT_006f7348,0x1a2f,&DAT_006dace0,0xff);
  f.slot4 = &DAT_006dace0;
  FUN_00406de0(f.slot4,f.x,f.y,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a30,&DAT_006dace0,0xff);
  f.slot5 = &DAT_006dace0;
  FUN_00406de0(f.slot5,f.x,f.y + 0xc,0,0xdc);
  LoadStringA(DAT_006f7348,0x22f3,&DAT_006dace0,0xff);
  f.slot6 = &DAT_006dace0;
  FUN_00406de0(f.slot6,0x1d2,f.y,0,0xdc);
  LoadStringA(DAT_006f7348,0x22f4,&DAT_006dace0,0xff);
  f.slot7 = &DAT_006dace0;
  FUN_00406de0(f.slot7,0x1d2,f.y + 0xc,0,0xdc);
  f.y = f.y + 0x19;
  for (; f.outer < 5; f.outer = f.outer + 1) {
    if ((byte)(&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == f.outer) {
      DAT_006dd4f8 = 'd';
    }
    else {
      DAT_006dd4f8 = '\v';
    }
    FUN_00406de0((&PTR_DAT_0071ce00)[*(short *)(&DAT_006e8b2e + f.outer * 0x24)],0xe4,f.y,0,
                 (int)(signed char)DAT_006dd4f8);
    if ((byte)(&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == f.outer) {
      sprintf(f.local_4c,&DAT_0071b2b8,*(undefined4 *)(&DAT_0069eb4c + DAT_006dc7e0 * 0xe78));
    }
    else {
      sprintf(f.local_4c,&DAT_0071b2bc,*(undefined4 *)(&DAT_006e8b30 + f.outer * 0x24));
    }
    FUN_004039a0(f.local_4c,0x14f,f.y,(int)(signed char)DAT_006dd4f8);
    f.count = 0;
    for (f.driver = 0; f.driver < 0xd; f.driver = f.driver + 1) {
      if (((&DAT_0069eb3b)[f.driver * 0xe78] != '\x02') &&
         ((byte)(&DAT_0069eb48)[f.driver * 0xe78] == f.outer)) {
        f.count = f.count + 1;
      }
    }
    f.helper = FUN_004f16f0((int)DAT_006dc7e0);
    sprintf(f.local_4c,&DAT_0071b2c0,f.count);
    FUN_00406de0(f.local_4c,0x195,f.y,0,(int)(signed char)DAT_006dd4f8);
    if ((f.helper < 0x10) && ((int)(char)(&DAT_0069df02)[f.helper * 0x20] == f.outer)) {
      FUN_004039a0(&DAT_0069e890 + (char)(&DAT_0069def0)[f.helper * 0x20] * 0x14,0x1d2,f.y,0);
    }
    else {
      f.scan = 0;
      while (((int)(char)(&DAT_0069df02)[f.scan * 0x20] != f.outer) && (f.scan < 0x10)) {
        f.scan = f.scan + 1;
      }
      if (f.scan >= 0x10) {
        LoadStringA(DAT_006f7348,0x22f5,&DAT_006dace0,0xff);
        f.slot8 = &DAT_006dace0;
        FUN_004039a0(f.slot8,0x1d2,f.y,0);
      }
      else {
        FUN_004039a0(&DAT_0069e890 + (char)(&DAT_0069def0)[f.scan * 0x20] * 0x14,0x1d2,f.y,0);
      }
    }
    f.y = f.y + 0x26;
  }
  if ((&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] != '\x05') {
    FUN_004f05b0((&DAT_0069eb48)[DAT_006dc7e0 * 0xe78],
                 &DAT_006e8b10 + (uint)(byte)(&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] * 0x24,
                 (&DAT_0069eb4b)[DAT_006dc7e0 * 0xe78]);
  }
  else {
    FUN_004f05b0(0xffffffff,0,0);
  }
}
