// MATCH: partial (masked 86.6%, 19 differ)
// Oracle function at virtual address 0x004a6450. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memchr memchr_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memchr
#undef sprintf
#undef strcpy
#undef strlen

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned char DAT_00718b64;
extern char s__s_c_s_00718b68[];
int memchr();
int sprintf();
int strcpy();
int strlen();

void FUN_004a6450(char param_1,char *param_2,char *param_3,undefined4 param_4)

{
  size_t sVar1;
  uint uVar2;
  byte local_28;
  char local_24 [20];
  void *local_10;
  undefined1 local_c;
  byte local_8;
  
  local_10 = memchr(local_24,0,100);
  local_c = 0;
  sprintf(local_24,&DAT_00718b64,param_4);
  sVar1 = strlen(local_24);
  local_28 = (byte)sVar1;
  uVar2 = (int)((sVar1 & 0xff) - 1) / 3;
  local_8 = (byte)uVar2;
  if (local_8 != 0) {
    local_24[(sVar1 & 0xff) + (uVar2 & 0xff)] = '\0';
    while (local_8 != 0) {
      local_24[(uint)(local_28 - 1) + (uint)local_8] = local_24[(local_28 - 1)];
      local_24[(uint)(local_28 - 2) + (uint)local_8] = local_24[(local_28 - 2)];
      local_28 = local_28 - 3;
      local_24[(uint)local_28 + (uint)local_8] = local_24[local_28];
      (local_8)--;
      local_24[(uint)local_28 + (uint)local_8] = ',';
    }
  }
  if (*param_3 == '~') {
    strcpy(param_2,local_24);
  }
  else {
    sprintf(param_2,s__s_c_s_00718b68,param_3,(int)param_1,local_24);
  }
}
