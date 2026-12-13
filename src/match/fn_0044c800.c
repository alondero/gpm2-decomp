// MATCH: exact
// Oracle function at virtual address 0x0044c800. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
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
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (short)(b))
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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_006be744;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411bf0(byte *param_1);
int strchr();
int strcpy();

int FUN_0044c800(char *param_1)

{
  char *local_70;
  int local_74;
  char local_6c [100];
  int local_8;
  
  local_8 = (int)DAT_006dd4f8;
  strcpy(local_6c,param_1);
  FUN_00411bf0(local_6c);
  local_70 = strchr(local_6c,0x3a);
  if (local_70 != (char *)0x0) {
    local_70 = local_70 + 1;
    *local_70 = '\0';
    local_70 = local_70 + 1;
  }
  DAT_006dd4f8 = 0xb;
  local_74 = FUN_004039a0(local_6c,DAT_006e8eec + 0xe,DAT_006be744 + 2,4) + 2;
  if (*local_70 == '~') {
    local_74 = DAT_006e8eec + 0xe;
  }
  if (local_70 != (char *)0x0) {
    local_74 = FUN_004039a0(local_70,local_74,DAT_006be744 + 2,6);
  }
  DAT_006dd4f8 = (undefined1)local_8;
  return local_74;
}
