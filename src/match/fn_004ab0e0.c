// MATCH: exact
// Oracle function at virtual address 0x004ab0e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ee;
extern short DAT_0061b262;
extern int DAT_00638ba8;
extern char DAT_0067db2a;
extern unsigned char DAT_0069eb3b;
extern short DAT_006b1ca2;
extern short DAT_006b1cac;
extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short _DAT_0064604c;
extern short _DAT_006b1ca8;
extern short _DAT_006b1caa;
undefined * FUN_004087b0(int param_1);
int FUN_00450270(int param_1,int param_2);
int FUN_004ab2b0(void);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_00523150(void);
undefined4 FUN_0052fb30(int param_1,UINT param_2);
int FUN_00531b00(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();


void FUN_004ab0e0(void)

{
  struct {
    char *caption;
    char *format;
    char text[200];
    int index;
  } local;

  FUN_00450270(1,1);
  FUN_00509e50(0x7f00);
  DAT_0061b262 = 5;
  if (DAT_0057b2ee == 0) {
    FUN_00523150();
  }
  FUN_004ab2b0();
  if (_DAT_0064604c != 0) {
    LoadStringA(DAT_006f7348,0x3b10,&DAT_006dace0,0xff);
    local.format = (char *)&DAT_006dace0;
    sprintf(local.text,local.format,FUN_004087b0((int)DAT_006b1ca2),
            (int)_DAT_006b1ca8,(int)_DAT_006b1caa,(int)DAT_006b1cac);
    DAT_0067db2a = 0;
    if (!((DAT_0057b2ee == 0) || ((DAT_0057b2ee != 99) && (DAT_0057b2ee != 1)))) {
    }
    else {
      LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
      local.caption = (char *)&DAT_006e8a00;
      FUN_00531b00(DAT_006e932c,local.text,local.caption,0);
    }
  }
  for (local.index = 0; local.index < 0x27; local.index = local.index + 1) {
    if ((*(byte *)(local.index * 0x606 + 0x514 + DAT_00638ba8) < 8) &&
       ((&DAT_0069eb3b)[*(short *)(local.index * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')) {
      FUN_0052fb30(local.index,0x3b9a);
    }
  }
}
