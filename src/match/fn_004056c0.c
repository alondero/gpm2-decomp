// MATCH: exact
// Oracle function at virtual address 0x004056c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _chdir _chdir_hidden
#define _getdcwd _getdcwd_hidden
#define _getdrive _getdrive_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _chdir
#undef _getdcwd
#undef _getdrive
#undef sprintf
#undef strcat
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

extern unsigned char DAT_006dadf0;
extern unsigned int DAT_006dc714;
extern unsigned char DAT_006dd3f0;
extern unsigned int DAT_006e8ee8;
extern unsigned short DAT_0071525c;
extern unsigned char DAT_00715278;
extern unsigned char DAT_007152b4;
extern char s_GPM2MICP_INI_00715260[];
extern char s_GPM2MICP_INI_0071529c[];
extern char s_GPM_PATHS_00715280[];
extern char s_GPM_PATHS_007152bc[];
extern char s__stunnel1_wtd_0071528c[];
extern char s_c__gpm2_00715270[];
extern char s_c__gpm2_007152ac[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int _chdir();
int _getdcwd();
int _getdrive();
int sprintf();
int strcat();
int strcpy();

void FUN_004056c0(void)

{
  undefined2 local_d0 [2];
  CHAR local_cc [200];
  
  local_d0[0] = DAT_0071525c;
  if (DAT_006dc714 != 0) {
    GetPrivateProfileStringA
              (s_GPM_PATHS_00715280,&DAT_00715278,s_c__gpm2_00715270,local_cc,200,
               s_GPM2MICP_INI_00715260);
    _chdir(local_cc);
  }
  DAT_006e8ee8 = _getdrive();
  _getdcwd(DAT_006e8ee8,&DAT_006dd3f0,0x104);
  strcpy(&DAT_006dadf0,&DAT_006dd3f0);
  strcat(&DAT_006dadf0,(char *)local_d0);
  sprintf(local_cc,s__stunnel1_wtd_0071528c,&DAT_006dadf0);
  if (FUN_00403340(local_cc,local_cc,0) == 0) {
    GetPrivateProfileStringA
              (s_GPM_PATHS_007152bc,&DAT_007152b4,s_c__gpm2_007152ac,&DAT_006dadf0,0x104,
               s_GPM2MICP_INI_0071529c);
    strcat(&DAT_006dadf0,(char *)local_d0);
  }
  return;
}
