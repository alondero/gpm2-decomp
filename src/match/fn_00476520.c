// MATCH: exact
// Oracle function at virtual address 0x00476520. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern char DAT_0069ee9c;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char s__d____00717e50[];
extern char s__d____00717e58[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_00476520(int param_1)

{
  struct {
    int sVar1;
    int local_34;
    char local_30[40];
    int local_8;
  } s;
  
  s.sVar1 = *(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x18);
  if (DAT_0069c994 == 0) {
    s.local_34 = 0xc5;
  }
  else if (DAT_0069c994 == 1) {
    s.local_34 = 0xa8;
  }
  else {
    s.local_34 = 0xda;
  }
  s.local_8 = 0x103;
  FUN_0049d850(s.local_34,0x54,0x28,0x14);
  DAT_006dd4f8 = 0xb;
  sprintf(s.local_30,s__d____00717e50,(int)s.sVar1);
  FUN_004039a0(s.local_30,s.local_34,0x5a,6);
  FUN_0049d850(s.local_8,0x6a,0x28,0x14);
  sprintf(s.local_30,s__d____00717e58,100 - s.sVar1);
  FUN_004039a0(s.local_30,s.local_8,0x6a,0);
  if (param_1 == 1) {
    FUN_0044d6a0(s.local_34,0x54,0x28,0x14);
    FUN_0044d6a0(s.local_8,0x6a,0x28,0x14);
  }
}
