// MATCH: exact
// Oracle function at virtual address 0x004654a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_0066d110;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
int FUN_00407c70(int param_1);
int FUN_00465570(undefined4 param_1);
int sprintf();

void FUN_004654a0(void)

{
  struct {
    char *title7;
    char *title5;
    char local_cc[200];
  } s;
  
  if (DAT_00645d02 == 5) {
    LoadStringA(DAT_006f7348,0x2406,&DAT_006dace0,0xff);
    s.title5 = &DAT_006dace0;
    FUN_00465570(s.title5);
  }
  else if (DAT_00645d02 == 7) {
    LoadStringA(DAT_006f7348,0x2700,&DAT_006dace0,0xff);
    s.title7 = &DAT_006dace0;
    sprintf(s.local_cc,s.title7,&DAT_0066d110);
    FUN_00465570(s.local_cc);
    FUN_00407c70((int)DAT_006dc7e0);
  }
}
