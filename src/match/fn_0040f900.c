// MATCH: exact
// Oracle function at virtual address 0x0040f900. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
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

extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
extern char s_c__gpm2_work_map_d_dat_00715a00[];
extern char s_c__gpm2_work_new3_allcols_pcx_007159c0[];
extern char s_c__gpm2_work_new3_mapcols_pcx_007159e0[];
undefined4 FUN_00403510(LPCSTR param_1,LPCCH param_2,UINT param_3);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_004126e0(void);
int memset();
int sprintf();

void FUN_0040f900(void)

{
  byte tt;
  uint qq;
  int aa;
  undefined1 *gg;
  undefined1 ww [256];
  unsigned char jj [256];
  byte *mm;
  char pp [100];
  
  gg = DAT_006dd4f4;
  mm = DAT_006b75f0;
  FUN_00411d80(s_c__gpm2_work_new3_allcols_pcx_007159c0,0);
  FUN_004126e0();
  FUN_00411d80(s_c__gpm2_work_new3_mapcols_pcx_007159e0,0);
  for (aa = 0; aa < 0xc; aa = aa + 1) {
    memset(ww,0xe,0x100);
    memset(jj,0,0x100);
    for (qq = 0; qq < 0x280; qq = qq + 1) {
      tt = *mm;
      if (jj[tt] == '\0') {
        ww[tt] = *gg;
        jj[tt] = '\x01';
      }
      mm = mm + 1;
      gg = gg + 1;
    }
    sprintf(pp,s_c__gpm2_work_map_d_dat_00715a00,aa);
    FUN_00403510(pp,ww,0x100);
  }
}
