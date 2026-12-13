// MATCH: exact
// Oracle function at virtual address 0x00464920. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern int DAT_006b7414;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00462e80(void);
int FUN_004641b0(int param_1,int param_2);
undefined4 FUN_00464a80(int param_1,int param_2,int param_3);
int FUN_00464bd0(int param_1,int param_2,int param_3,undefined1 param_4);
int FUN_00477e50(void);
int FUN_004e5950(undefined4 param_1,undefined4 param_2,undefined4 param_3);

void FUN_00464920(void)

{
  int ff;
  int ss;

  if (DAT_00715090 == 1) {
    FUN_00406e20(0);
    FUN_00464a80(DAT_0069c994,(int)DAT_006dc7e0,DAT_0069c99c);
    FUN_00464a80((int)DAT_006dc7e0,DAT_0069c994,DAT_006b7414);
    FUN_00464bd0(DAT_0069c994,(int)DAT_006dc7e0,DAT_0069c99c,1);
    FUN_00464bd0((int)DAT_006dc7e0,DAT_0069c994,DAT_006b7414,0);
    FUN_004e5950(0x25,DAT_0069c994,(int)DAT_006dc7e0);
    LoadStringA(DAT_006f7348,0x1ef0,&DAT_006e8a00,0xff);
    ff = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x960,&DAT_006dace0,0xff);
    ss = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c,ss,ff,0);
    FUN_00406e20(4);
    FUN_004641b0((int)DAT_006dc7e0,DAT_0069c99c);
    FUN_00477e50();
  }
  else if (DAT_00715090 == 0) {
    FUN_00406e20(4);
    FUN_00462e80();
  }
}
