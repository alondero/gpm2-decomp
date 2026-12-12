// MATCH: exact
// Oracle function at virtual address 0x0041fd80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069d244;
extern char DAT_0069d248;
extern char DAT_0069d254;
extern char DAT_006ac4e4;
extern char DAT_006ac4e8;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char DAT_006ad154;
extern char DAT_006ad158;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char DAT_006b3d28;
extern char DAT_006b3d34;
extern char DAT_006b3d38;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern int DAT_006dc704;
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern char DAT_006e9328;
extern char DAT_00715e10;
extern char DAT_00715e14;
extern char DAT_00715e18;
extern char DAT_00715e1c;
extern char DAT_00715e20;
extern char DAT_00715e24;
extern char DAT_00715e28;
extern char DAT_00715e2c;
extern char DAT_00715e30;
extern char DAT_00715e34;
extern char DAT_00715e38;
extern char DAT_00715e3c;
extern char DAT_00715e40;
extern char DAT_00715e44;
extern char DAT_00715e48;
extern char DAT_00715e4c;
extern char DAT_00715e50;
extern int DAT_0071760c;
extern char s_persbutt_edy_00715e00[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0040bd00(void);
int FUN_004203c0(void);
int FUN_00422a10(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int sprintf();

void FUN_0041fd80(void)

{
  char local_88 [132];
  
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_persbutt_edy_00715e00,DAT_006dc704,0x5280);
  DAT_006b3d28 = 1;
  DAT_006b742c = 0xf4;
  FUN_0044e0e0(FUN_004203c0,FUN_00422a10,FUN_0040bd00);
  FUN_0044e240(0,&DAT_00715e10,0x21f,0x195,2,0x400d,1,5,0);
  switch(DAT_006e9328) {
  case 4:
    sprintf(local_88,&DAT_00715e14,*(undefined4 *)(&DAT_006b3d34 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x225,0x104,0x264,0x114,0,9,local_88,0x100);
    sprintf(local_88,&DAT_00715e18,*(undefined4 *)(&DAT_006b3d38 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x247,0x11c,0x264,300,0,2,local_88,0x100);
    sprintf(local_88,&DAT_00715e1c,*(undefined4 *)(&DAT_006b3d44 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x21a,0x138,0x264,0x148,0,8,local_88,0x100);
    sprintf(local_88,&DAT_00715e20,*(undefined4 *)(&DAT_006b3d48 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x21a,0x14c,0x264,0x15c,0,8,local_88,0x100);
    break;
  case 5:
    sprintf(local_88,&DAT_00715e24,*(undefined4 *)(&DAT_006ac4e4 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x225,0x104,0x264,0x114,0,9,local_88,0x100);
    sprintf(local_88,&DAT_00715e28,*(undefined4 *)(&DAT_006ac4e8 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x247,0x11c,0x264,300,0,2,local_88,0x100);
    sprintf(local_88,&DAT_00715e2c,*(undefined4 *)(&DAT_006ac4f4 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x21a,0x138,0x264,0x148,0,8,local_88,0x100);
    sprintf(local_88,&DAT_00715e30,*(undefined4 *)(&DAT_006ac4f8 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x21a,0x14c,0x264,0x15c,0,8,local_88,0x100);
    break;
  case 6:
    sprintf(local_88,&DAT_00715e34,*(undefined4 *)(&DAT_006ad154 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x225,0x104,0x264,0x114,0,9,local_88,0x100);
    sprintf(local_88,&DAT_00715e38,*(undefined4 *)(&DAT_006ad158 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x247,0x11c,0x264,300,0,2,local_88,0x100);
    sprintf(local_88,&DAT_00715e3c,*(undefined4 *)(&DAT_006ad164 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x21a,0x138,0x264,0x148,0,8,local_88,0x100);
    sprintf(local_88,&DAT_00715e40,*(undefined4 *)(&DAT_006ad168 + DAT_006e8b04 * 0x4c));
    FUN_0046f600(0x21a,0x14c,0x264,0x15c,0,8,local_88,0x100);
    break;
  case 7:
    sprintf(local_88,&DAT_00715e44,*(undefined4 *)(&DAT_0069d244 + DAT_006e8b04 * 0x4e));
    FUN_0046f600(0x225,0x104,0x264,0x114,0,9,local_88,0x100);
    sprintf(local_88,&DAT_00715e48,*(undefined4 *)(&DAT_0069d248 + DAT_006e8b04 * 0x4e));
    FUN_0046f600(0x247,0x11c,0x264,300,0,2,local_88,0x100);
    sprintf(local_88,&DAT_00715e4c,(uint)(byte)(&DAT_0069d254)[DAT_006e8b04 * 0x4e]);
    FUN_0046f600(0x21a,0x138,0x264,0x148,0,2,local_88,0x100);
    FUN_0044e800(0,0xd7,0xb2,1,1);
    break;
  }
  FUN_0044e240(0,&DAT_00715e50,0x1d9,0x195,2,0,1,7,0);
  DAT_006ba6e4 = DAT_0071760c;
  FUN_0044ead0(0);
}
