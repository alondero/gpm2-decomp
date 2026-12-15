// MATCH: exact
// Oracle function at virtual address 0x0046d490. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b4809;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044af20(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044ff50(int param_1);

void FUN_0046d490(int param_1,int param_2)

{
  struct {
    char *text;
    int loop;
    int row;
    int base;
    int start;
    int limit;
  } frame;
  
  frame.start = 0;
  frame.limit = 3;
  frame.row = FUN_0044ff50(0x46);
  frame.base = frame.row;
  if (param_1 != -1) {
    frame.limit = param_1;
    frame.start = frame.limit;
  }
  frame.row = frame.row + frame.start;
  frame.base = frame.base + frame.start;
  DAT_006dd4f8 = 0xb;
  for (frame.loop = frame.start; frame.limit >= (frame.loop + 0); frame.loop = frame.loop + 1) {
    FUN_0044af20(*(int *)(&DAT_00692f74 + frame.row * 0x40) + 0x14,
                 *(undefined4 *)(&DAT_00692f78 + frame.row * 0x40),0x4a,0x13,0);
    LoadStringA(DAT_006f7348,
                (byte)(&DAT_006b4809)[((&frame.loop)[0] + DAT_0069c994 * 0x1b0) + DAT_0069c998 * 0x90] +
                0x3ab7,&DAT_006dace0,0xff);
    frame.text = &DAT_006dace0;
    FUN_004039a0(frame.text,*(int *)(&DAT_00692f74 + frame.row * 0x40) + 0x18,
                 *(int *)(&DAT_00692f78 + frame.row * 0x40) + 3,0);
    frame.row = frame.row + 1;
  }
  if (param_2 != 0) {
    if (param_1 == -1) {
      FUN_0044d6a0(*(int *)(&DAT_00692f74 + frame.base * 0x40) + 0x14,
                   *(undefined4 *)(&DAT_00692f78 + frame.base * 0x40),200,0x3c);
    }
    else {
      FUN_0044d6a0(*(int *)(&DAT_00692f74 + frame.base * 0x40) + 0x14,
                   *(undefined4 *)(&DAT_00692f78 + frame.base * 0x40),100,0x14);
    }
  }
}
