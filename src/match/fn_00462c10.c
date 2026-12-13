// MATCH: exact
// Oracle function at virtual address 0x00462c10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_0069ee9c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
int FUN_004433b0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int sprintf();

void FUN_00462c10(unsigned int param_1)

{
  struct {
    int address;
    int value;
    char buffer[100];
  } local_6c;
  
  local_6c.value = (int)*(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78);
  FUN_00476150(0x14,0x7c,100,0x10,100 - *(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78),100,4);
  LoadStringA(DAT_006f7348,0x1d80,&DAT_006dace0,0xff);
  local_6c.address = (int)&DAT_006dace0;
  sprintf(local_6c.buffer,local_6c.address,100 - local_6c.value,local_6c.value);
  FUN_004433b0(local_6c.buffer,0x14,0x69,200,0);
  if (param_1 != 0) {
    FUN_0044d6a0(0x14,0x69,200,0x29);
  }
}
