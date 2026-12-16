// MATCH: exact
// Oracle function at virtual address 0x00460720. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f9c;
extern unsigned char DAT_0069eb5a;
extern char DAT_0069eb60;
extern char DAT_0069f4ec;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_00717680;
extern char DAT_00717698;
int FUN_00409dc0(char param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,int *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1,int param_2);
int FUN_00450ad0(void);
int FUN_00453950(void);
int FUN_00460c70(void);
int FUN_00461290(void);
int FUN_00473090(int param_1,int param_2,int param_3,int param_4);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
undefined * FUN_004a6370(undefined4 param_1);
int sprintf();

void FUN_00460720(void)

{
  struct frame {
    int c_f8;
    int c_f4;
    int c_f0;
    int c_ec;
    int c_e8;
    int c_e4;
    int c_e0;
    int c_dc;
    int c_d8;
    int c_d4;
    int local_d4;
    int local_d0;
    char local_cc [200];
  } f;
  
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    FUN_00453950();
    break;
  case 2:
    FUN_00460c70();
    break;
  case 3:
    FUN_00461290();
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      f.local_d4 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      f.local_d4 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (f.local_d4 >= 100) {
      FUN_00450ad0();
    }
    else {
      if (DAT_006e8ef0 == '\n') {
        f.local_d0 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        f.local_d0 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.local_d0] == '\0') {
        if (*(uint *)(&DAT_00717680 + f.local_d0 * 4) >
            *(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78)) {
          LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
          f.c_d4 = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x2419,&DAT_006dace0,0xff);
          f.c_d8 = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,f.c_d8,f.c_d4,0);
        }
        else {
          LoadStringA(DAT_006f7348,f.local_d0 + 0x1cca,&DAT_006e8a00,0xff);
          f.c_dc = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x1cd5,&DAT_006dace0,0xff);
          f.c_e0 = (int)&DAT_006dace0;
          sprintf(f.local_cc,f.c_e0,f.c_dc,FUN_004a6370(*(undefined4 *)(&DAT_00717680 + f.local_d0 * 4)),&DAT_006e8a00);
          LoadStringA(DAT_006f7348,0x1cd4,&DAT_006dace0,0xff);
          f.c_e4 = (int)&DAT_006dace0;
          if (FUN_0044d760(DAT_006e932c,f.local_cc,f.c_e4,4) == 6) {
            FUN_00475390((int)DAT_006dc7e0,0x1b,*(undefined4 *)(&DAT_00717680 + f.local_d0 * 4));
            if (*(int *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78) != 0) {
              (&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.local_d0] = 1;
              (&DAT_0069eb60)[DAT_006dc7e0 * 0xe78 + f.local_d0] = 0x10;
              FUN_00450010(DAT_00717610);
            }
            FUN_0044ead0(0);
          }
        }
      }
      else if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.local_d0] == '\x02') {
        LoadStringA(DAT_006f7348,f.local_d0 + 0x1cca,&DAT_006e8a00,0xff);
        f.c_e8 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x1cdb,&DAT_006dace0,0xff);
        f.c_ec = (int)&DAT_006dace0;
        sprintf(f.local_cc,f.c_ec,f.c_e8,FUN_004a6370(*(undefined4 *)(&DAT_00717698 + f.local_d0 * 4)));
        LoadStringA(DAT_006f7348,0x1cd4,&DAT_006dace0,0xff);
        f.c_f0 = (int)&DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c,f.local_cc,f.c_f0,4) == 6) {
          FUN_00475390((int)DAT_006dc7e0,0x1c,*(undefined4 *)(&DAT_00717698 + f.local_d0 * 4));
          (&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.local_d0] = 0;
          FUN_00473090(DAT_00717610,DAT_00717610,0,0);
          FUN_00450270(DAT_00717610,0);
          FUN_0044ead0(0);
        }
      }
      else {
        LoadStringA(DAT_006f7348,0x1cd4,&DAT_006e8a00,0xff);
        f.c_f4 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x2415,&DAT_006dace0,0xff);
        f.c_f8 = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c,f.c_f8,f.c_f4,0);
      }
    }
    break;
  }
}
