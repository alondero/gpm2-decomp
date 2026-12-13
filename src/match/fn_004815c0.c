// MATCH: exact
// Oracle function at virtual address 0x004815c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00715080;
extern short DAT_00718778;
extern char s_tracks_track_d_pcx_007187dc[];
extern char s_tracks_track_da_pcx_007187f0[];
extern char s_tracks_track_da_pcx_00718818[];
extern char s_tracks_trakbase_pcx_00718804[];
extern char s_tracks_trakbase_pcx_0071882c[];
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_004126e0(void);
int FUN_00412720(void);
int sprintf();

void FUN_004815c0(int param_1)

{
  char local_cc [200];
  
  sprintf(local_cc,s_tracks_track_d_pcx_007187dc,(int)DAT_00718778);
  FUN_00411d80(local_cc,0x14);
  FUN_00412720();
  if (param_1 != 0) {
    sprintf(local_cc,s_tracks_track_da_pcx_007187f0,(int)DAT_00718778);
    FUN_00411d80(local_cc,4);
    FUN_00411d80(s_tracks_trakbase_pcx_00718804,0x34);
    FUN_004126e0();
  }
  else {
    sprintf(local_cc,s_tracks_track_da_pcx_00718818,(int)DAT_00718778);
    FUN_00411d80(local_cc,0x14);
    FUN_00411d80(s_tracks_trakbase_pcx_0071882c,0x34);
    FUN_004126e0();
  }
  DAT_00715080 = 0x12;
}
