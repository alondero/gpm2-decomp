// MATCH: exact
// Oracle function at virtual address 0x004d75a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern unsigned int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b3d28;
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
int FUN_00450ad0(void);
int FUN_004d71a0(void);
int FUN_004d7290(void);
int FUN_004d7960(void);
int FUN_004de500(int param_1,int param_2);
int FUN_004de580(int param_1,int param_2,int param_3,int param_4);

void FUN_004d75a0(void)

{
  struct frame {
    int gg;
    int ww;
    int local_10;
    int jj;
    int mm;
  } f;
  
  switch(DAT_00717610) {
  case 0:
    if (DAT_00645d02 != 10) {
      FUN_00409dc0(0);
    }
    break;
  case 1:
    LoadStringA(DAT_006f7348,0x9f9,&DAT_006e8a00,0xff);
    f.mm = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x23a3,&DAT_006dace0,0xff);
    f.jj = (int)&DAT_006dace0;
    if (FUN_0044d760(DAT_006e932c,f.jj,f.mm,0x34) == 6) {
      DAT_006b3d28 = 1;
      *(undefined2 *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = 0;
      FUN_004d7290();
    }
    break;
  case 2:
    FUN_004d71a0();
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      f.local_10 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      f.local_10 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (f.local_10 >= 100) {
      FUN_00450ad0();
    }
    else {
      DAT_0069c994 = DAT_00717610 + -2;
      DAT_0069c998 = FUN_004de500((int)DAT_006dc7e0,DAT_0069c994);
      if (DAT_0069c998 == 0) {
        LoadStringA(DAT_006f7348,0x9f9,&DAT_006e8a00,0xff);
        f.ww = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x9f8,&DAT_006dace0,0xff);
        f.gg = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c,f.gg,f.ww,0x30);
      }
      else {
        DAT_0069c99c = FUN_004de580((int)DAT_006dc7e0,DAT_0069c994,0xffffffff,1);
        FUN_004d7960();
      }
    }
    break;
  }
}
