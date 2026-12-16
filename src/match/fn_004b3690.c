// MATCH: exact
// Oracle function at virtual address 0x004b3690. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
typedef DWORD MCIERROR;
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

extern unsigned short DAT_006b4754;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_00715008;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern char s_gpm2_wal__0071946c[];
extern char s_gpm2_wav__00719460[];
MCIERROR FUN_004b3770(byte param_1,undefined4 param_2,undefined4 param_3);
int strcat();
int strcpy();

void FUN_004b3690(undefined4 param_1,LPCSTR param_2)

{
  char local_6c [100];
  HFILE local_8;
  
  local_8 = _lopen(param_2,0);
  if (local_8 == -1) {
    strcpy(local_6c,&DAT_00715008);
    local_6c[3] = 0;
    if ((DAT_006b4754 & 2) != 0) {
      strcat(local_6c,s_gpm2_wav__00719460);
    }
    else {
      strcat(local_6c,s_gpm2_wal__0071946c);
    }
  }
  else {
    local_6c[0] = '\0';
  }
  _lclose(local_8);
  strcat(local_6c,param_2);
  strcpy(&DAT_007192c0,local_6c);
  strcpy(&DAT_007191f8,local_6c);
  FUN_004b3770(0,DAT_006e932c,local_6c);
  return;
}
