// MATCH: exact
// Oracle function at virtual address 0x00460350. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb5a;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00717680;
extern unsigned char DAT_00717698;
extern unsigned char DAT_007176b0;
extern unsigned char DAT_00717a40;
extern unsigned char DAT_00717a44;
extern unsigned char DAT_00717a48;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);

void FUN_00460350(void)

{
  struct {
    int old_id;
    char *loop_string;
    char *string6;
    char *string5;
    char *string4;
    char *string3;
    char *string2;
    char *string1;
    int row;
    int state;
    int y;
    int width;
    int xbase[6];
    int ybase[6];
    UINT id;
  } f;

  f.row = 0;
  f.id = 0x1cca;
  f.ybase[0] = 0x220;
  f.ybase[1] = 0x1d5;
  f.ybase[2] = 0x1d0;
  f.ybase[3] = 0x1cc;
  f.ybase[4] = 0x213;
  f.ybase[5] = 0x21f;
  f.xbase[0] = 0x95;
  f.xbase[1] = 0xd9;
  f.xbase[2] = 0x89;
  f.xbase[3] = 0x122;
  f.xbase[4] = 0x14c;
  f.xbase[5] = 0x55;
  FUN_0040bd30(0x42);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b0d,&DAT_006dace0,0xff);
  f.string1 = &DAT_006dace0;
  f.width = FUN_004039a0(f.string1,0x1e,0x35,4);
  LoadStringA(DAT_006f7348,0x1cd4,&DAT_006dace0,0xff);
  f.string2 = &DAT_006dace0;
  FUN_004039a0(f.string2,f.width + 8,0x35,6);
  f.y = 0x38;
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1f0f,&DAT_006dace0,0xff);
  f.string3 = &DAT_006dace0;
  FUN_00403d00(f.string3,0x10b,f.y,0);
  LoadStringA(DAT_006f7348,0x1f10,&DAT_006dace0,0xff);
  f.string4 = &DAT_006dace0;
  FUN_00403d00(f.string4,0x14f,f.y,0);
  LoadStringA(DAT_006f7348,0x1f11,&DAT_006dace0,0xff);
  f.string5 = &DAT_006dace0;
  FUN_00403d00(f.string5,0x18e,f.y,0);
  LoadStringA(DAT_006f7348,0x1f14,&DAT_006dace0,0xff);
  f.string6 = &DAT_006dace0;
  FUN_00403d00(f.string6,0x18e,f.y + 0x10,0);
  DAT_006dd4f8 = 0xb;
  for (; f.row < 6; f.row = f.row + 1) {
    f.y = f.row * 0x14 + 0x5c;
    f.old_id = f.id;
    f.id = f.id + 1;
    LoadStringA(DAT_006f7348,f.old_id,&DAT_006dace0,0xff);
    f.loop_string = &DAT_006dace0;
    FUN_004039a0(f.loop_string,0x23,f.y,0);
    FUN_004a61e0(&DAT_00717a40,*(undefined4 *)(&DAT_00717680 + f.row * 4),0xf0,f.y,0);
    FUN_004a61e0(&DAT_00717a44,*(undefined4 *)(&DAT_00717698 + f.row * 4),0x136,f.y,0);
    FUN_004a61e0(&DAT_00717a48,*(undefined4 *)(&DAT_007176b0 + f.row * 4),0x17c,f.y,0);
    f.state = (uint)(byte)(&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.row];
    if (f.state == 1) {
      FUN_004091c0(0,0xd2,f.row * 0x14 + 0x5c,0x14,0x14,DAT_006f7344 + 0xc60c);
    }
    if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.row] == '\x02') {
      f.state = f.row * 2 + 1;
    }
    else if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.row] == '\x01') {
      f.state = f.row * 2;
    }
    else {
      f.state = -1;
    }
    if (f.state >= 0) {
      FUN_004091c0(f.state,f.ybase[f.row],f.xbase[f.row],0x41,0x41,DAT_006f7344);
    }
  }
}
