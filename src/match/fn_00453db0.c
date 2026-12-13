// MATCH: exact
// Oracle function at virtual address 0x00453db0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern short DAT_0069eb24;
extern unsigned char DAT_0069ec0e;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006adb1e;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_00717780;
extern char DAT_00717784;
extern char DAT_00717788;
extern char DAT_0071778c;
extern char DAT_00717790;
extern char DAT_00717794;
extern char DAT_00717798;
extern char DAT_0071779c;
extern char DAT_007177a0;
extern char DAT_007177a4;
extern char DAT_007177a8;
extern char DAT_007177ac;
extern char DAT_007177b0;
extern char DAT_007177b4;
extern char DAT_007177b8;
extern char DAT_007177bc;
extern char DAT_007177c0;
extern char DAT_007177c4;
extern char DAT_007177c8;
extern char DAT_007177cc;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ea90(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004544d0(void);
int FUN_00455820(void);
int FUN_004e06a0(int param_1);

void FUN_00453db0(void)

{
  HCURSOR local_pad;
  int local_c;
  char *hCursor;
  
  local_pad = SetCursor(LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f02));
  DAT_006dc704 = DAT_006e8ed0;
  if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
    FUN_0044e0e0(FUN_004544d0,FUN_00455820,FUN_00407550);
  }
  else {
    FUN_0044e0e0(FUN_004544d0,FUN_00455820,FUN_0040bd00);
  }
  if (DAT_00645d02 == 6) {
    FUN_0044e240(0,&DAT_00717780,0x23a,0x167,4,0x6c,0,0xfffffff7,0);
    FUN_0044e240(0,&DAT_00717784,0x23a,0x135,4,0x6c,0,0xfffffff5,0);
  }
  else {
    FUN_0044e240(0,&DAT_00717788,0x23a,0x167,4,0x6c,0,0xfffffff7,0);
    LoadStringA(DAT_006f7348,0x19e7,&DAT_006dace0,0xff);
    hCursor = &DAT_006dace0;
    FUN_0044e240(0,hCursor,0x1e0,0x1a9,2,0x70,1,0,0);
    FUN_00450010(DAT_0071760c + -1);
  }
  if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
    FUN_00450010(DAT_0071760c + -1);
    FUN_00450010(DAT_0071760c + -2);
  }
  FUN_0044e240(0,&DAT_0071778c,0x23a,0x199,4,0x400d,0,0xfffffff9,0);
  FUN_0044e240(0,&DAT_00717790,0x92,0x1a9,0,0x20,0,0,2);
  if ((DAT_00645d02 == 5) || (DAT_00645d02 == 6)) {
    FUN_00450010(DAT_0071760c + -1);
  }
  FUN_0044e240(0,&DAT_00717794,0x1d4,0x14e,4,0x39,0,1,0);
  FUN_0044e240(0,&DAT_00717798,0x1b7,0x58,4,0x34,0,3,0);
  FUN_0044e240(0,&DAT_0071779c,0xd8,0x14e,4,0x36,0,5,0);
  FUN_0044e240(0,&DAT_007177a0,0xbb,0x58,4,0x31,0,7,0);
  FUN_0044e240(0,&DAT_007177a4,0x10f,0x58,4,0x32,0,9,0);
  FUN_0044e240(0,&DAT_007177a8,300,0x14e,4,0x37,0,0xb,0);
  FUN_0044e240(0,&DAT_007177ac,0x180,0x14e,4,0x38,0,0xd,0);
  FUN_0044e240(0,&DAT_007177b0,0x163,0x58,4,0x33,0,0xf,0);
  FUN_0044e240(0,&DAT_007177b4,0x20b,0x58,4,0x35,0,0x11,0);
  if (((&DAT_0069f98a)[DAT_006dc7e0 * 0xe78] != '\0') && (DAT_00645d02 != 6)) {
    FUN_0044fe20(1,0);
  }
  if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
    FUN_0044e240(0,&DAT_007177b8,0x23a,0x135,4,0x30,0,0x13,0);
    if (DAT_00645d02 == 7) {
      FUN_00450010(DAT_0071760c + -1);
    }
    FUN_0044e240(0,&DAT_007177bc,0x43,0x3a,1,0,0,0x57,0x8000);
    FUN_0044e240(0,&DAT_007177c0,0x23a,0x167,4,0x6c,0,0xfffffff5,0);
  }
  else {
    FUN_0044e240(0,&DAT_007177c4,0x23a,0x103,4,0x30,0,0x13,0);
    if ((((DAT_00645d02 == 0) && ((&DAT_0069ec0e)[DAT_006dc7e0 * 0xe78] == '\0')) &&
        (DAT_0069eb24 == 0)) && (DAT_006adb1e == '\0')) {
      FUN_00450010(DAT_0071760c + -1);
    }
    FUN_0044e240(0,&DAT_007177c8,0x43,0x3a,1,0,0,0x57,0x8000);
    FUN_0044e240(0,&DAT_007177cc,0x23a,0x135,4,0x6c,0,0xfffffff5,0);
  }
  if (DAT_00645d02 == 6) {
    FUN_00450010(DAT_0071760c + -1);
  }
  if (DAT_00645d02 == 0) {
    FUN_004508b0();
  }
  else if (DAT_00645d02 == 6) {
    for (local_c = 0; local_c < 0xb; local_c = local_c + 1) {
      FUN_00450010(local_c + 5);
    }
  }
  else if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
    FUN_00450010(0xf);
  }
  FUN_0044ea90(0);
  if (DAT_00645d02 == 0) {
    FUN_004e06a0(0x16);
  }
}
