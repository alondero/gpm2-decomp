// MATCH: exact
// Oracle function at virtual address 0x0046db80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069f136;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
undefined * FUN_004a6370(undefined4 param_1);
undefined * FUN_004a63b0(undefined4 param_1);
int sprintf();

undefined4 FUN_0046db80(int param_1,int param_2,uint param_3)

{
  struct {
    char *body3;
    char *title3;
    char *title2;
    char *format;
    char *second;
    char *first;
    char local_cc[200];
  } s;

  if (*(int *)(&DAT_0069f136 + param_1 * 0xe78) < param_2) {
    LoadStringA(DAT_006f7348,0x26fa,&DAT_006e8a00,0xff);
    s.first = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x26f9,&DAT_006dace0,0xff);
    s.second = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,s.second,s.first,0);
  }
  else if (*(uint *)(&DAT_0069f4ec + param_1 * 0xe78) < param_3) {
    LoadStringA(DAT_006f7348,0x26fb,&DAT_006dace0,0xff);
    s.format = &DAT_006dace0;
    sprintf(s.local_cc,s.format,FUN_004a6370(param_3),FUN_004a63b0(*(undefined4 *)(&DAT_0069f4ec + param_1 * 0xe78)));
    LoadStringA(DAT_006f7348,0x26fa,&DAT_006e8a00,0xff);
    s.title2 = &DAT_006e8a00;
    FUN_0044d760(DAT_006e932c,s.local_cc,s.title2,0);
  }
  else {
    if ((param_3 == 0) || (param_2 == 0)) {
      LoadStringA(DAT_006f7348,0x26fa,&DAT_006e8a00,0xff);
      s.title3 = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x26fd,&DAT_006dace0,0xff);
      s.body3 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,s.body3,s.title3,0);
    }
    else {
      return 1;
    }
  }
  return 0;
}
