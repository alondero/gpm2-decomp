// MATCH: exact
// Oracle function at virtual address 0x004555d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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
extern char DAT_0069f136;
extern char DAT_0069f13a;
extern char DAT_0069f142;
extern char DAT_0069f146;
extern char DAT_0069f14e;
extern char DAT_0069f152;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717810;
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int strcpy();

void FUN_004555d0(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  struct {
    int cache;
    char text[20];
    int saved;
  } f;
  
  f.saved = (int)DAT_006dd4f8;
  DAT_006dd4f8 = 0xb;
  if (param_5 != 0) {
    LoadStringA(DAT_006f7348,0x3b05,&DAT_006dace0,0xff);
    f.cache = (int)&DAT_006dace0;
    strcpy(f.text,f.cache);
    FUN_004039a0(f.text,param_2 - (FUN_00407d40(f.text,0) + 0x19),param_3 + 3,0);
  }
  if (DAT_006dc7e0 == DAT_0069c994) {
    switch (param_1) {
    case 0:
      FUN_00476150(param_2 + 2,param_3 + 1,0x50,0x10,
                   *(undefined4 *)(&DAT_0069f142 + DAT_006dc7e0 * 0xe78),
                   *(undefined4 *)(&DAT_0069f146 + DAT_006dc7e0 * 0xe78),4);
      break;
    case 1:
      FUN_00476150(param_2 + 2,param_3 + 1,0x50,0x10,
                   *(undefined4 *)(&DAT_0069f14e + DAT_006dc7e0 * 0xe78),
                   *(undefined4 *)(&DAT_0069f152 + DAT_006dc7e0 * 0xe78),4);
      break;
    case 2:
      FUN_00476150(param_2 + 2,param_3 + 1,0x50,0x10,
                   *(undefined4 *)(&DAT_0069f136 + DAT_006dc7e0 * 0xe78),
                   *(undefined4 *)(&DAT_0069f13a + DAT_006dc7e0 * 0xe78),4);
      break;
    }
  }
  else {
    FUN_00476150(param_2 + 2,param_3 + 1,0x50,0x10,100,100,4);
    FUN_00403d00(&DAT_00717810,param_2 + 0x2d,param_3 + 3,0);
  }
  if (param_4 != 0) {
    FUN_0044d6a0(param_2,param_3,0x55,0x21);
  }
  DAT_006dd4f8 = (undefined1)f.saved;
}
