// MATCH: partial (masked 84.9%, 22 differ)
// Oracle function at virtual address 0x004e0fa0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_005c80fa;
extern unsigned char DAT_005c8100;
extern short DAT_006dc7e0;
extern unsigned char DAT_00715008;
extern unsigned char DAT_00716122;
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_004e1190(char *param_1);
int strcat();
int strcpy();

undefined4
FUN_004e0fa0(LPCSTR param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  undefined4 uVar1;
  char local_78 [100];
  char *local_14;
  UINT local_10;
  int local_c;
  HFILE local_8;
  
  if ((DAT_005c80fa >= 0x25) && (0x27 >= DAT_005c80fa)) {
    DAT_005c8100 = 0;
  }
  else {
    FUN_00403340(param_1,&DAT_005c8100,5000);
    local_8 = _lopen(param_1,0);
    if (local_8 == -1) {
      strcpy(local_78,&DAT_00715008);
      strcat(local_78,param_1);
      local_8 = _lopen(local_78,0);
      if (local_8 == -1) {
        return 0;
      }
    }
    local_10 = _lread(local_8,&DAT_005c8100,5000);
    _lclose(local_8);
    local_14 = &DAT_005c8100;
    for (local_c = 0; local_c < ((int)local_10 + 0); local_c = local_c + 1) {
      if (*local_14 == '\r') {
        *local_14 = ' ';
      }
      else if (*local_14 == '\n') {
        *local_14 = '~';
      }
      else if (*local_14 == '\x1a') break;
      local_14 = 1 + local_14;
    }
    *local_14 = '\0';
  }
  if ((DAT_005c80fa >= 0x25) && (0x28 >= DAT_005c80fa)) {
  }
  else {
    *(uint *)(&DAT_00716122 + (&DAT_006dc7e0)[0] * 4) =
         *(uint *)(&DAT_00716122 + DAT_006dc7e0 * 4) | 1 << (DAT_005c80fa - 0x14 & 0x1f);
  }
  FUN_004e1190(&DAT_005c8100);
  uVar1 = FUN_00406de0(&DAT_005c8100,param_2,param_3,param_4,param_5);
  return uVar1;
}
