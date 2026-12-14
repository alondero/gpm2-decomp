// MATCH: exact
// Oracle function at virtual address 0x00417370. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_006adb21;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00417370(int param_1)

{
  struct {
    byte *text_else;
    byte *text_second;
    byte *text_first;
    int top[1];
    int left;
  } local;
  
  local.top[0] = 0x2b;
  local.left = 0x153;
  if ((byte)(&DAT_006adb21)[DAT_0069c994 * 0xae] == DAT_006dc7e0) {
    local.left = 0x24;
  }
  DAT_006dd4f8 = 0xb;
  if (DAT_0069c99c == 0) {
    LoadStringA(DAT_006f7348,0x13e,&DAT_006dace0,0xff);
    local.text_first = &DAT_006dace0;
    FUN_004039a0(local.text_first,local.top[0] + local.left,100,0);
  }
  else if (DAT_0069c99c == 1) {
    LoadStringA(DAT_006f7348,0x13f,&DAT_006dace0,0xff);
    local.text_second = &DAT_006dace0;
    FUN_004039a0(local.text_second,local.top[0] + local.left,100,0);
  }
  else {
    LoadStringA(DAT_006f7348,0x136,&DAT_006dace0,0xff);
    local.text_else = &DAT_006dace0;
    FUN_004039a0(local.text_else,local.top[0] + local.left,100,0);
  }
  if ((param_1 & 4) == 0) {
    FUN_0044d670(local.left + 0x2b,100,10,0x75);
  }
}
