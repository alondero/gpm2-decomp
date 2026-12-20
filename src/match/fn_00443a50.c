// MATCH: exact
// Oracle function at virtual address 0x00443a50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define ZEXT24(x) ((unsigned int)(short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_006b6604;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_0040bd30(char param_1);
int FUN_004428f0(int param_1);
int FUN_00443bd0(int param_1,int param_2);
int FUN_0044af20(int param_1,int param_2,int param_3,int param_4,int param_5);
char * FUN_00477ad0(char *param_1,char *param_2);

void FUN_00443a50(void)

{
  struct {
    int ff2;
    int ff1;
    int counter;
    int y;
    int x;
    char buf[32];
  } s;
  
  FUN_0040bd30(0x13);
  FUN_0044af20(0x1cc,0x32,0x98,0x14a,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3af3,&DAT_006dace0,0xff);
  s.ff1 = (int)&DAT_006dace0;
  FUN_004039a0(s.ff1,0x1d1,0x38,0);
  LoadStringA(DAT_006f7348,0x3af2,&DAT_006dace0,0xff);
  s.ff2 = (int)&DAT_006dace0;
  FUN_004039a0(s.ff2,0x21,0x14,4);
  DAT_006dd4f8 = 0xb;
  for (s.counter = 0; s.counter < 0x14; s.counter = s.counter + 1) {
    s.x = (s.counter % 5) * 0x51 + 0x21;
    s.y = (s.counter / 5 & 3U) * 100 + 0x32;
    FUN_00477ad0((&PTR_s_Brazil_0071e800)[*(short *)(&DAT_006b6604 + s.counter * 0x94)],s.buf);
    FUN_00403d00(s.buf,s.x + 0x22,s.y + 0x46,0);
  }
  for (s.counter = 0; s.counter < 0x10; s.counter = s.counter + 2 - 1) {
    FUN_00443bd0(s.counter,0);
  }
  FUN_004428f0(1);
}
