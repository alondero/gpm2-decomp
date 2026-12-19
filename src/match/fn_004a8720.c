// MATCH: exact
// Oracle function at virtual address 0x004a8720. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern void *DAT_0053e188;
extern char DAT_0066d110;
extern short DAT_0066d250;
extern short DAT_0066d262;
extern unsigned short DAT_0066e508;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern char DAT_006b65f0;
extern char DAT_006be700;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern unsigned char DAT_0071505c;
extern short DAT_00718778;
extern char DAT_00718c2c;
extern char DAT_00718c30;
extern unsigned short _DAT_006514ce;
extern unsigned short _DAT_0066d3cc;
extern char s_tracks_track_d_ttd_00718c18[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 __stdcall FUN_004a8840();
int sprintf();


void FUN_004a8720(void)

{
  if ((DAT_0066e508 & 8) != 0) {
    DAT_00718778 = DAT_0066d250 + 1;
  }
  else {
    DAT_00718778 = (&DAT_0069cf0e)[DAT_0069eb24] + 1;
  }
  sprintf(&DAT_006be700,s_tracks_track_d_ttd_00718c18,(int)DAT_00718778);
  if (FUN_00403340(&DAT_006be700,DAT_00713cf0,0) == 0) {
    DAT_00718778 = 0x11;
  }
  sprintf(&DAT_006be700,&DAT_00718c2c,(int)DAT_00718778);
  _DAT_0066d3cc = 0;
  DAT_0066d262 = 0;
  _DAT_006514ce = 0;
  if (DAT_0071505c != '\0') {
    DAT_0053e188 = (void *)FUN_004a8840;
    DialogBoxParamA(DAT_006f7348,&DAT_00718c30,DAT_006e932c,DAT_0053e188,0);
  }
  *(_copy_148 *)(&DAT_0066d110) = *(_copy_148 *)((undefined4 *)(&DAT_006b65f0 + (DAT_00718778 + -1) * 0x94));
}
