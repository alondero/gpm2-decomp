// MATCH: exact
// Oracle function at virtual address 0x00407bb0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_006ac440;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_007153fc;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00407c70(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00407bb0(undefined4 param_1,int param_2)

{
  struct {
    int string;
    int box_x;
    int width;
    int header_x;
    int saved;
  } f;

  f.saved = (int)DAT_006dd4f8;
  f.header_x = 0x140;
  f.box_x = 0x1f4;
  if ((byte)DAT_007153fc != '\0') {
    DAT_006dd4f8 = 10;
    LoadStringA(DAT_006f7348,0x12f6,&DAT_006dace0,0xff);
    f.string = (int)&DAT_006dace0;
    f.width = FUN_004039a0(f.string,f.header_x,4,7);
    FUN_004039a0(&DAT_006ac440,f.width + 4,4,7);
    FUN_00407c70(param_1);
    DAT_006dd4f8 = (char)f.saved;
    if ((param_2 & 4) == 0) {
      FUN_0044d6a0(f.box_x,4,0x8c,0x14);
    }
  }
}
