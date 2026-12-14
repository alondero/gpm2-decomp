// MATCH: exact
// Oracle function at virtual address 0x00458b00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_006dfb10;
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);

void FUN_00458b00(int param_1,int param_2)

{
  struct {
    int temp;
    int y;
    int x;
    int part;
  } f;

  f.x = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  f.y = *(int *)(&DAT_00692f78 + param_1 * 0x40);
  f.part = 0xc;
  if (((int)(short)DAT_00645d02 == 5) || ((int)(short)DAT_00645d02 == 7)) {
    param_2 = param_2 + 1;
    f.x = f.x - 0x20;
  }
  f.x = f.x + 0x20;
  f.temp = f.part;
  f.part = f.part + 1;
  FUN_004097f0(f.temp,f.x,f.y,0x20,0x20,&DAT_006dfb10);
  while (0 < --param_2) {
    f.x = f.x + 0x20;
    FUN_004097f0(f.part,f.x,f.y,0x20,0x20,&DAT_006dfb10);
  }
  f.x = f.x + 0x20;
  FUN_004097f0(f.part + 1,f.x,f.y,0x20,0x20,&DAT_006dfb10);
}
