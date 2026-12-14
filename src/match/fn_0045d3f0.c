// MATCH: exact
// Oracle function at virtual address 0x0045d3f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00680410;
extern char DAT_00680600;
extern int DAT_00680f7c;
extern int DAT_00680f80;
extern char DAT_006907de;
extern int DAT_006909dc;
extern short DAT_006909e4;
extern char DAT_006909e6;
extern unsigned char DAT_0069eb5d;
extern char DAT_006ac4d1;
extern char DAT_006ac4f0;
extern char DAT_006ad160;
extern char DAT_006b3d40;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern char DAT_007179dc;
extern char DAT_007179e0;
extern char DAT_007179e4;
extern int _DAT_00645fca;
extern char s_continue_edy_007179bc[];
extern char s_tunnel1_wtd_007179b0[];
extern char s_windbutt_edy_007179cc[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0040bd00(void);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_004508b0(void);
int FUN_0045c0a0(int param_1);
int FUN_0045d700(void);
int FUN_0045d7e0(void);
undefined * FUN_004a6370(undefined4 param_1);
undefined4 FUN_004c17b0(int param_1,int param_2);
int sprintf();


void FUN_0045d3f0(void)

{
  struct {
    int vv;
    int ff;
    HFILE hFile;
    char uVar1;
    char pad[3];
    char local_cc[200];
  } frame;
  
  if ((&DAT_0069eb5d)[DAT_006dc7e0 * 0xe78] != '') {
    LoadStringA(DAT_006f7348,0x1d24,&DAT_006dace0,0xff);
    frame.ff = (int)&DAT_006dace0;
    sprintf(frame.local_cc,frame.ff,FUN_004a6370(50000));
    LoadStringA(DAT_006f7348,0x1d25,&DAT_006dace0,0xff);
    frame.vv = (int)&DAT_006dace0;
    if (FUN_0044d760(DAT_006e932c,frame.local_cc,frame.vv,4) == 7) {
      return;
    }
  }
  FUN_004c17b0((int)DAT_006dc7e0,0x32);
  frame.uVar1 = DAT_006ac4d1;
  DAT_006ac4d1 = 1;
  _DAT_00645fca = 0;
  FUN_0045c0a0(0);
  DAT_006ac4d1 = frame.uVar1;
  frame.hFile = _lopen(s_tunnel1_wtd_007179b0,0);
  _lread(frame.hFile,&DAT_006907de,2);
  _lread(frame.hFile,&DAT_00680600,0x960);
  _lclose(frame.hFile);
  DAT_006909e6 = 0;
  DAT_006909e4 = 0;
  DAT_006909dc = 0;
  DAT_00680410 = 0x1e - ((&DAT_006ac4f0)[(FUN_004416b0((int)DAT_006dc7e0) + 0) * 0x4c] +
                         (&DAT_006ad160)[(FUN_00441710((int)DAT_006dc7e0) + 0) * 0x4c] +
                         (&DAT_006b3d40)[FUN_00441650((int)DAT_006dc7e0) * 0x4c]);
  DAT_00680410 = 0;
  DAT_00680f80 = 0;
  DAT_00680f7c = DAT_00680f80;
  DAT_006dc704 = DAT_006f7344;
  FUN_00403340(s_continue_edy_007179bc,DAT_006f7344,0x14a0);
  FUN_00403340(s_windbutt_edy_007179cc,DAT_006dc704 + 0x14a0,0x2940);
  FUN_0044e0e0(FUN_0045d700,FUN_0045d7e0,FUN_0040bd00);
  FUN_0044e240(0,&DAT_007179dc,0x23a,0x199,4,0x400d,0,1,0);
  FUN_0044e240(0,&DAT_007179e0,0x1ae,0x199,4,0x20,0,3,0);
  FUN_0044e240(0,&DAT_007179e4,500,0x199,4,0x401b,0,5,0);
  FUN_0044e980(0,0x1e7,0x14,0x41,0x49);
  FUN_0044e980(0,0x22d,0x14,0x41,0x49);
  FUN_004508b0();
  FUN_0044ead0(0);
}
