// MATCH: exact
// Oracle function at virtual address 0x004103e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#include <windows.h>
#undef sprintf
#undef strcat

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

extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_006b3d28;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715410;
extern unsigned char DAT_00715be8;
extern unsigned char DAT_00715bec;
extern unsigned char DAT_00715bf0;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_004875c0(void);
int FUN_004f4b30(void);
int FUN_004f5540(void);
int FUN_004f55b0(void);
int FUN_004f8bf0(void);
int FUN_004f8c20(void);
int sprintf();
int strcat();

int FUN_004103e0(void)

{
  struct {
    char *title4;
    char *title3;
    char *title2;
    char *title1;
    int result;
    char text[500];
  } s;

  if (DAT_00715410 != 0) {
    return 2;
  }
  DAT_00715410 = 1;
  FUN_004f5540();
  FUN_004f8bf0();
  LoadStringA(DAT_006f7348,0x128e,&DAT_006dace0,0xff);
  s.title1 = &DAT_006dace0;
  sprintf(s.text,&DAT_00715be8,s.title1);
  if (DAT_006b3d28 != 0) {
    strcat(s.text,&DAT_00715bec);
    LoadStringA(DAT_006f7348,0x3b81,&DAT_006dace0,0xff);
    s.title2 = &DAT_006dace0;
    strcat(s.text,s.title2);
  }
  strcat(s.text,&DAT_00715bf0);
  LoadStringA(DAT_006f7348,0x251c,&DAT_006dace0,0xff);
  s.title3 = &DAT_006dace0;
  strcat(s.text,s.title3);
  LoadStringA(DAT_006f7348,0x12ef,&DAT_006e8a00,0xff);
  s.title4 = &DAT_006e8a00;
  s.result = FUN_0044d760(DAT_006e932c,s.text,s.title4,0x31);
  if (s.result == 2) {
    FUN_004f8c20();
    FUN_004f55b0();
  }
  else {
    FUN_004f4b30();
  }
  if ((DAT_0066dc37 != 0) || ((DAT_0066e508 & 8) != 0)) {
    FUN_004875c0();
  }
  DAT_00715410 = 0;
  return s.result;
}
