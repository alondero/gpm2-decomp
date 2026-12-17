// MATCH: exact
// Oracle function at virtual address 0x0048a950. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern short DAT_00647458;
extern int *DAT_00661138;
extern int DAT_0066d1b0;
extern char DAT_00678a00;
extern char DAT_00678a04;
extern char DAT_006be700;
extern short DAT_00718778;
extern char s_tracks_track_d_trk_00718904[];
extern char s_tracks_track_d_ttd_00718918[];
undefined4 FUN_00403510(LPCSTR param_1,LPCCH param_2,UINT param_3);
int FUN_00412f40(long param_1,int param_2,int param_3);
int FUN_004130c0(void);
int FUN_0048aa60(uint param_1,uint param_2);
int sprintf();
int strcpy();

void FUN_0048a950(void)

{
  struct frame {
    char local_2c [32];
    undefined4 local_c;
    undefined4 local_8;
  } f;
  
  f.local_8 = 0xd3;
  f.local_c = 0x36;
  sprintf(f.local_2c,s_tracks_track_d_trk_00718904,(int)DAT_00718778);
  DAT_0066d1b0 = &DAT_00678a00;
  DAT_00661138 = DAT_0066d1b0;
  DAT_0066d1b0 = DAT_0066d1b0 + 4;
  DAT_00647458 = 0;
  f.local_8 = FUN_00412f40(f.local_8,0x280,0);
  f.local_c = FUN_00412f40(f.local_c,0x1cc,0);
  FUN_0048aa60(f.local_8,f.local_c);
  *(short *)DAT_00661138 = DAT_00647458 + -2;
  sprintf(f.local_2c,s_tracks_track_d_ttd_00718918,(int)DAT_00718778);
  strcpy(&DAT_006be700,f.local_2c);
  FUN_004130c0(0);
  _asm mov eax, dword ptr DAT_0066d1b0
  _asm sub eax, dword ptr DAT_00661138
  _asm and eax, 0xfffffffe
  _asm sar eax, 0
  _asm push eax
  _asm mov eax, dword ptr DAT_00661138
  _asm push eax
  _asm push offset DAT_006be700
  _asm call FUN_00403510
  _asm add esp, 0xc
}
