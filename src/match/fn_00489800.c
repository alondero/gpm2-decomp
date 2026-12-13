// MATCH: exact
// Oracle function at virtual address 0x00489800. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_00638bb0;
extern int DAT_0066d258;
extern int DAT_0066d25c;
extern short DAT_0066d3b4;
extern char DAT_0066d410;
extern short DAT_00678a00;
extern char DAT_006811a0;
extern char DAT_006b6604;
extern unsigned int DAT_00713cf0;
extern short DAT_00718778;
extern unsigned short _DAT_00638800;
extern char s_flagpics_edy_007188a8[];
extern char s_tinycars_edy_007188cc[];
extern char s_tracks_file_d_trd_007188f0[];
extern char s_tracks_track_d_trk_007188b8[];
extern char s_tracks_track_d_ttd_007188dc[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int sprintf();


void FUN_00489800(void)

{
  char local_68 [100];
  
  FUN_00403460(s_flagpics_edy_007188a8,&DAT_0066d410,0x800,
               *(undefined2 *)(&DAT_006b6604 + (DAT_00718778 + -1) * 0x94));
  sprintf(local_68,s_tracks_track_d_trk_007188b8,(int)DAT_00718778);
  FUN_00403340(local_68,&DAT_00678a00,20000);
  FUN_00403340(s_tinycars_edy_007188cc,DAT_00713cf0,0x5a68);
  sprintf(local_68,s_tracks_track_d_ttd_007188dc,(int)DAT_00718778);
  FUN_00403340(local_68,&DAT_00638bb0,0x140);
  DAT_0066d3b4 = DAT_00678a00 * 2;
  _DAT_00638800 = 0x16b;
  sprintf(local_68,s_tracks_file_d_trd_007188f0,(int)DAT_00718778);
  FUN_00403340(local_68,&DAT_006811a0,0xf63e);
  DAT_0066d258 = (int)DAT_0066d3b4 / 3;
  DAT_0066d25c = (DAT_0066d3b4 * 2) / 3;
  DAT_0066d258 &= -2;
  DAT_0066d25c &= -2;
}
