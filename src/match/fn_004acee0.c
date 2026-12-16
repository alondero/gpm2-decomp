// MATCH: exact
// Oracle function at virtual address 0x004acee0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _chdir _chdir_hidden
#define _chdrive _chdrive_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _chdir
#undef _chdrive
#undef strcmp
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

extern unsigned char DAT_0053e258;
extern unsigned char DAT_006dd3f0;
extern unsigned int DAT_006e8ee8;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_00718dd0;
extern unsigned char DAT_007190a0;
extern char s___gcf_00718ed8[];
extern char s___gps_00718cc8[];
extern char s___gps_007190a8[];
extern char s_tmp_back_zzz_007190b0[];
extern char s_tmp_back_zzz_007190c0[];
int FUN_004ad080(undefined4 param_1,int param_2);
int FUN_004ad420(undefined4 param_1,undefined4 param_2,undefined4 param_3);
undefined4 FUN_004ad4e0(LPCSTR param_1,int param_2,int param_3);
undefined4 FUN_004ad7e0(LPCSTR param_1,int param_2,int param_3);
int _chdir();
int _chdrive();
int strcmp();
int strcpy();

int FUN_004acee0(int param_1)

{
  int local_8;
  
  local_8 = 4;
  if (param_1 == 8) {
    if (strcmp(&DAT_00718dd0,&DAT_007190a0) != 0) {
      strcpy(s___gps_00718cc8,&DAT_00718dd0);
    }
    else {
      strcpy(s___gps_00718cc8,s___gps_007190a8);
    }
  }
  else {
    strcpy(s___gps_00718cc8,s___gcf_00718ed8);
  }
  if (param_1 != 2) {
    _chdrive(DAT_006e8ee8);
    _chdir(&DAT_00718dd0);
  }
  else {
    _chdrive(DAT_006e8ee8);
    _chdir(s___gcf_00718ed8);
  }
  FUN_004ad080(DAT_006e932c,param_1);
  if (FUN_004ad420(DAT_006e932c,s___gps_00718cc8,&DAT_0053e258) != 0) {
    FUN_004ad7e0(s_tmp_back_zzz_007190b0,1,0);
    local_8 = FUN_004ad4e0(s___gps_00718cc8,param_1,0);
    if (local_8 != 0) {
      _chdrive(DAT_006e8ee8);
      _chdir(&DAT_006dd3f0);
      local_8 = FUN_004ad4e0(s_tmp_back_zzz_007190c0,8,0);
      if (local_8 != 0) {
        MessageBeep(0);
      }
    }
  }
  else {
    local_8 = 2;
  }
  _chdrive(DAT_006e8ee8);
  _chdir(&DAT_006dd3f0);
  return local_8;
}
