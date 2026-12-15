// MATCH: exact
// Oracle function at virtual address 0x004548b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern short DAT_006dc7e0;
extern short DAT_00645d02;
int FUN_0040d630(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_00454a30(int param_1,int param_2,int param_3);
int FUN_00454e70(undefined4 param_1);
int FUN_00454f30(int param_1);
int FUN_004555a0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0045a1d0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_004548b0(int param_1,int param_2)

{
  struct {
    int selected;
    int y;
    int x;
    int height;
    int width;
  } f;

  f.selected = FUN_00454e70((int)DAT_006dc7e0);
  f.x = *(int *)(&DAT_00692f74 + (param_1 + 5) * 0x40);
  f.y = *(int *)(&DAT_00692f78 + (param_1 + 5) * 0x40);
  f.width = *(int *)(&DAT_00692f7c + (param_1 + 5) * 0x40) -
            *(int *)(&DAT_00692f74 + (param_1 + 5) * 0x40);
  f.height = *(int *)(&DAT_00692f80 + (param_1 + 5) * 0x40) -
             *(int *)(&DAT_00692f78 + (param_1 + 5) * 0x40);
  if (param_1 >= 0) {
    FUN_0049d850(f.x + -0xb,f.y,f.width + 0x12,f.height + 0x1a);
    FUN_0044eb90(param_1 + 5,4);
    FUN_00454f30(param_1 + 0xb);
    FUN_0044d6a0(f.x + -0xb,f.y,f.width + 0x12,f.height + 0x1a);
    FUN_00454a30(param_1,param_1,param_2);
  }
  if ((int)DAT_00645d02 != 6) {
  }
  FUN_0045a1d0(DAT_0069c994,DAT_0069c998,0x191,0x19b,param_2);
  FUN_0040d630(param_2);
  FUN_004555a0(0x56,0x3a,param_2);
  if (param_2 != 0) {
    FUN_0044d6a0(0xd2,0x1ae,0xdc,0x20);
  }
}
