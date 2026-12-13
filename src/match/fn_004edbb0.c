// MATCH: exact
// Oracle function at virtual address 0x004edbb0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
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

extern unsigned int DAT_005b03e4;
extern unsigned char DAT_00715008;
int FUN_004edd10(int param_1);
undefined4 FUN_004ee790(LPCSTR param_1);
undefined4 FUN_004ee7d0(LPVOID param_1,int param_2);
int strcat();
int strcpy();

int FUN_004edbb0(int param_1,char *param_2)

{
  char local_d0 [200];
  int local_8;
  
  local_8 = FUN_004ee790(param_2);
  if (local_8 < 0) {
    strcpy(local_d0,&DAT_00715008);
    strcat(local_d0,param_2);
    param_2 = local_d0;
    local_8 = FUN_004ee790(param_2);
  }
  if (local_8 >= 0) {
    local_8 = FUN_004ee7d0(param_1,0x80);
    if (local_8 >= 0) {
      *(char **)(param_1 + 0x84) = param_2;
      if (*(unsigned short *)(param_1 + 4) == 0xaf12) {
        *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) * 1000) / 0x46;
        _llseek(DAT_005b03e4,*(LONG *)(param_1 + 0x50),0);
        return 0;
      }
      if (*(unsigned short *)(param_1 + 4) == 0xaf11) {
        *(undefined4 *)(param_1 + 0x50) = 0x80;
        *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) * 1000) / 0x46;
        return 0;
      }
      else {
        local_8 = -2;
      }
    }
    FUN_004edd10(1);
  }
  return local_8;
}
