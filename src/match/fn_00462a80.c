// MATCH: exact
// Oracle function at virtual address 0x00462a80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb66;
extern unsigned char DAT_0069eb6c;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned short DAT_00716120;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0040bd30(char param_1);
int FUN_00462c10(int param_1);
int sprintf();

void FUN_00462a80(void)

{

  int ff;
  int cc;
  int ss;
  char local_6c [100];
  int local_8;
  
  local_8 = (short)DAT_00716120 + 1;
  FUN_0040bd30(0x43);
  if (*(ushort *)(&DAT_0069eb66 + DAT_006dc7e0 * 0xe78) < DAT_00716120) {
    local_8 = local_8 + -1;
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1d7e,&DAT_006dace0,0xff);
  ff = (int)&DAT_006dace0;
  sprintf(local_6c,ff,local_8);
  FUN_004039a0(local_6c,0x14,0x37,6);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x1d7f,&DAT_006dace0,0xff);
  ss = (int)&DAT_006dace0;
  sprintf(local_6c,ss,local_8);
  FUN_004039a0(local_6c,0x14,0x47,0);
  LoadStringA(DAT_006f7348,0x1d81,&DAT_006dace0,0xff);
  cc = (int)&DAT_006dace0;
  sprintf(local_6c,cc,local_8,
          ((int)(byte)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] < 100 ? (int)(byte)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] : 100) > 0 ?
          ((int)(byte)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] < 100 ? (int)(byte)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] : 100) : 0);
  FUN_004039a0(local_6c,0x14,0x92,0);
  FUN_00462c10(0);
}
