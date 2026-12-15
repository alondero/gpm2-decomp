// MATCH: exact
// Oracle function at virtual address 0x004f0ae0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c998;
extern char DAT_0069eb3c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ef350(void);
int FUN_004f2e30(undefined4 param_1);

void FUN_004f0ae0(void)

{
  struct {
    int control;
    char *bodytext;
    char *titletext;
  } frame;
  
  switch (DAT_00717610) {
  case 0:
    if ((int)(short)DAT_00645d02 == 10) {
    }
    else {
      FUN_00409dc0(0);
    }
    break;
  case 1:
    if ((uint)(byte)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] == 5) {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      frame.titletext = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x22ea,&DAT_006dace0,0xff);
      frame.bodytext = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,frame.bodytext,frame.titletext,0);
      goto screen_done;
    }
    if ((int)(short)DAT_00645d02 == 10) {
      FUN_004c3df0();
    }
    else {
      FUN_004ef350();
    }
    break;
  default:
    if ((int)(char)DAT_006e8ef0 == 10) {
      frame.control = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      frame.control = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (frame.control < 100) {
      DAT_0069c998 = DAT_00717610 - 2;
      if ((int)(char)DAT_006e8ef0 == 10) {
        DAT_0069c998 = *(undefined4 *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        DAT_0069c998 = *(undefined4 *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      FUN_0044ead0(0);
      FUN_004f2e30(1);
    }
    else {
      FUN_00450ad0();
    }
    break;
  }
screen_done:
  ;
}
