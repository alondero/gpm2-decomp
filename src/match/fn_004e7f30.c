// MATCH: partial (masked 99.5%, 1 differ)
// Oracle function at virtual address 0x004e7f30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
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

extern unsigned char DAT_006dd4f8;
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00407d40(int param_1,undefined4 param_2);
int strcpy();
int strlen();

void FUN_004e7f30(char *param_1,undefined4 param_2,int param_3,undefined1 param_4,int param_5,
                 int param_6)

{
  size_t local_e0;
  char local_dc [200];
  int local_14;
  int local_10;
  char local_c;
  char *local_8;
  
  local_14 = 0;
  local_8 = local_dc;
  strcpy(local_8,param_1);
  do {
    local_10 = FUN_00407d40(local_8,param_5);
    if (param_6 >= local_10) {
      DAT_006dd4f8 = param_4;
      FUN_00403d00(local_8,param_2,param_3,param_5);
      local_14 = 1;
    }
    else {
      for (local_e0 = strlen(local_8) - 1; (int)local_e0 >= 0; local_e0 = local_e0 - 1) {
        local_c = local_8[local_e0];
        if ((local_c == ' ') || (local_c == '-')) {
          local_8[local_e0] = '\0';
          local_10 = FUN_00407d40(local_8,param_5);
          if (local_10 <= param_6) {
            FUN_00403d00(local_8,param_2,param_3,param_5);
            if ((param_5 == 9) || (param_5 == 10)) {
              param_3 = param_3 + 0x1b;
            }
            else {
              param_3 = param_3 + 0xf;
            }
            local_8 = local_8 + (local_e0 + 1);
            if (*local_8 == '\0') {
              local_14 = 1;
            }
            break;
          }
          local_8[local_e0] = local_c;
        }
      }
    }
  } while (local_14 == 0);
}
