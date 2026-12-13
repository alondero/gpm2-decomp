// MATCH: exact
// Oracle function at virtual address 0x004655a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069def6;
extern char DAT_0069eb35;
extern char DAT_0069eb66;
extern char DAT_006b47fa;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0046ec20(void);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
undefined * FUN_004a6370(undefined4 param_1);
int FUN_004cff40(int param_1,int param_2);
int FUN_004d0030(undefined4 param_1,int param_2);
int FUN_004d0200(int param_1,int param_2,undefined2 param_3);
int sprintf();

int FUN_004655a0(int param_1,int param_2)

{
  struct {
    char *title2;
    char *title1;
    undefined4 value;
    int result;
    char text[200];
  } s;

  s.value = FUN_004cff40(param_1,param_2);
  s.result = 0;
  if ((*(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) == -1) ||
     (0xfe <= *(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0))) {
    LoadStringA(DAT_006f7348,0x242b,&DAT_006dace0,0xff);
    s.title1 = &DAT_006dace0;
    sprintf(s.text,s.title1,FUN_004a6370(s.value));
    LoadStringA(DAT_006f7348,0x67,&DAT_006dace0,0xff);
    s.title2 = &DAT_006dace0;
    if (FUN_0044d760(DAT_006e932c,s.text,s.title2,4) == 6) {
      FUN_004d0200(param_1,param_2,*(ushort *)(&DAT_0069eb66 + DAT_006dc7e0 * 0xe78) - 0x7cc);
      FUN_00475390((int)DAT_006dc7e0,0xf,FUN_004d0030(param_1,1));
      FUN_00475390((int)DAT_006dc7e0,0x10,
                   *(undefined4 *)
                    (&DAT_0069def6 + (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20));
      FUN_0046ec20();
      s.result = 1;
    }
  }
  else {
    s.result = 1;
  }
  return s.result;
}
