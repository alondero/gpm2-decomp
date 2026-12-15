// MATCH: exact
// Oracle function at virtual address 0x0047f320. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern char DAT_0069ec30;
extern int DAT_006b7430;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char s__d____00718720[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_0047f320(int param_1,int param_2)

{
  struct {
    int row;
    int left;
    int value;
    char text[12];
  } f;

  f.left = 0x131;
  f.row = param_1 * 0x14 + 0x9b;
  f.value = (uint)(byte)(&DAT_0069ec30)[(&DAT_006b7430)[DAT_0069c994 + param_1] * 6 +
                                         DAT_006dc7e0 * 0xe78];
  FUN_0049d850(f.left,f.row,100,0x10);
  FUN_0049d850(f.left + 0x96,f.row,0x22,0x10);
  FUN_00476150(f.left,f.row,100,0x10,f.value,100,4);
  DAT_006dd4f8 = 0xb;
  sprintf(f.text,s__d____00718720,f.value);
  FUN_004039a0(f.text,f.left + 0x96,f.row,0);
  if (param_2 != 0) {
    FUN_0044d6a0(f.left,f.row,200,0x11);
  }
}
