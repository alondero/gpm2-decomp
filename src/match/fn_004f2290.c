// MATCH: exact
// Oracle function at virtual address 0x004f2290. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT12(x) ((char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_00692f9c;
extern unsigned char DAT_0069c874;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069eb52;
extern unsigned char DAT_0069eb54;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern signed char DAT_006dd4f8;
extern unsigned char DAT_006dfa30;
extern unsigned char DAT_006dfa4e;
extern unsigned char DAT_006dfa50;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071b2d8;
extern unsigned char DAT_0071b2dc;
extern unsigned char DAT_0071b2e0;
extern unsigned char *PTR_DAT_0071ce00;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1,undefined4 param_2,undefined4 param_3);
int sprintf();

void FUN_004f2290(void)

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
    int count_index;
    uint value;
    int row;
    int loop;
    int width;
    char text[152];
    int count;
  } f;
  
  f.value = 0;
  FUN_0040bd30(0x1a);
  FUN_00429f90();
  LoadStringA(DAT_006f7348,0x3af6,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  f.width = FUN_00406de0(f.slot0,0x1e,0x35,4,0xb) + 10;
  LoadStringA(DAT_006f7348,0x223f,&DAT_006dace0,0xff);
  f.slot1 = &DAT_006dace0;
  FUN_00406de0(f.slot1,f.width,0x35,6,0xb);
  f.row = 0x43;
  LoadStringA(DAT_006f7348,0x891,&DAT_006dace0,0xff);
  f.slot2 = &DAT_006dace0;
  FUN_00406de0(f.slot2,0xc6,f.row,0,0xdc);
  LoadStringA(DAT_006f7348,0x892,&DAT_006dace0,0xff);
  f.slot3 = &DAT_006dace0;
  sprintf(f.text,f.slot3,(uint)DAT_0069c874);
  FUN_00406de0(f.text,0x11e,f.row,0,0xdc);
  LoadStringA(DAT_006f7348,0x2240,&DAT_006dace0,0xff);
  f.slot4 = &DAT_006dace0;
  FUN_00406de0(f.slot4,0x15f,f.row,0,0xdc);
  LoadStringA(DAT_006f7348,0x2241,&DAT_006dace0,0xff);
  f.slot5 = &DAT_006dace0;
  FUN_00406de0(f.slot5,0x15f,f.row + 0xc,0,0xdc);
  f.row = f.row + 0x18;
  for (f.loop = 0; f.loop < 5; f.loop = f.loop + 1) {
    f.value = *(uint *)(&DAT_00692f9c + (f.loop + 2) * 0x40);
    if ((byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78] == f.value) {
      DAT_006dd4f8 = 'd';
    }
    else {
      DAT_006dd4f8 = '\v';
    }
    FUN_00406de0((&PTR_DAT_0071ce00)[*(short *)(&DAT_006dfa4e + f.value * 0x24)],0xc6,f.row,0,
                 DAT_006dd4f8);
    if ((byte)(&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] == f.value) {
      sprintf(f.text,&DAT_0071b2d8,*(undefined4 *)(&DAT_0069eb54 + DAT_006dc7e0 * 0xe78));
    }
    else {
      sprintf(f.text,&DAT_0071b2dc,*(undefined4 *)(&DAT_006dfa50 + f.value * 0x24));
    }
    FUN_00406de0(f.text,0x11e,f.row,0,(int)DAT_006dd4f8);
    f.count = 0;
    for (f.count_index = 0; f.count_index < 0xd; f.count_index = f.count_index + 1) {
      if (((&DAT_0069eb3b)[f.count_index * 0xe78] != '\x02') &&
         ((byte)(&DAT_0069eb50)[f.count_index * 0xe78] == f.value)) {
        f.count = f.count + 1;
      }
    }
    sprintf(f.text,&DAT_0071b2e0,f.count);
    FUN_00406de0(f.text,0x16a,f.row,0,(int)DAT_006dd4f8);
    f.row = f.row + 0x26;
  }
  if ((&DAT_0069eb50)[DAT_0069c994 * 0xe78] == '\x05') {
    DAT_006dd4f8 = 'd';
  }
  else {
    DAT_006dd4f8 = '\v';
  }
  LoadStringA(DAT_006f7348,900,&DAT_006dace0,0xff);
  f.slot6 = &DAT_006dace0;
  FUN_00406de0(f.slot6,0xc6,f.row,0,(int)DAT_006dd4f8);
  LoadStringA(DAT_006f7348,900,&DAT_006dace0,0xff);
  f.slot7 = &DAT_006dace0;
  FUN_00406de0(f.slot7,0x11e,f.row,0,(int)DAT_006dd4f8);
  f.count = 0;
  for (f.count_index = 0; f.count_index < 0xd; f.count_index = f.count_index + 1) {
    if ((&DAT_0069eb50)[f.count_index * 0xe78] == '\x05') {
      f.count = f.count + 1;
    }
  }
  FUN_004037b0(f.count,0x16a,f.row,(int)DAT_006dd4f8);
  if ((&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] != '') {
    FUN_004f05b0((&DAT_0069eb50)[DAT_006dc7e0 * 0xe78],
                 &DAT_006dfa30 + (uint)(byte)(&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] * 0x24,
                 (&DAT_0069eb52)[DAT_006dc7e0 * 0xe78]);
  }
  else {
    FUN_004f05b0(0xffffffff,0,0);
  }
}
