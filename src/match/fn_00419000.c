// MATCH: exact
// Oracle function at virtual address 0x00419000. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ee;
extern int DAT_0069c994;
extern char DAT_0069f2a2;
extern char DAT_0069f4ec;
extern char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern char DAT_006adb8a;
extern char DAT_006adb8b;
extern char DAT_006b3d28;
extern int DAT_006b7414;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
int FUN_00413200(void);
int FUN_0042b430(void);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);

void FUN_00419000(void)

{
  int pp;
  int mm;
  int jj;
  int ww;
  switch (DAT_00715090) {
  case 0: {
    if ((&DAT_006adb22)[DAT_0069c994 * 0xae] == '\x02') {
      LoadStringA(DAT_006f7348,0x12e,&DAT_006e8a00,0xff);
      pp = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x2768,&DAT_006dace0,0xff);
      mm = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,mm,pp,0);
    }
    if (DAT_006b7414 < *(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78)) {
      FUN_00406e20(4);
      FUN_00475390((int)DAT_006dc7e0,0xe,DAT_006b7414);
      (&DAT_0069f2a2)[DAT_006dc7e0 * 0xe78]++;

      (&DAT_006adb21)[DAT_0069c994 * 0xae] = 0xe;
      (&DAT_006adb8a)[DAT_0069c994 * 0xae] = 0;
      (&DAT_006adb8b)[DAT_0069c994 * 0xae] = 0;
      FUN_0042b430();
      FUN_00413200();
      DAT_006b3d28 = 1;
    }
    else {
      FUN_00406e20(0);
      LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
      jj = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x2419,&DAT_006dace0,0xff);
      ww = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,ww,jj,0);
    }
  }
  break;
  case 1:
    FUN_00406e20(0);
    if (DAT_0057b2ee != 0) {
      FUN_0044ead0(0);
    }
    break;
  }
}
