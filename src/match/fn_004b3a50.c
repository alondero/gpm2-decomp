// MATCH: exact
// Oracle function at virtual address 0x004b3a50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#include <windows.h>
typedef DWORD MCIERROR;
#undef strcmp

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

extern int DAT_005caf60;
extern int DAT_0061b23c;
extern int DAT_0061b250;
extern int DAT_0061b258;
extern int DAT_0061b25c;
extern int DAT_006e932c;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern unsigned char DAT_007194a0;
int FUN_004810e0(void);
int FUN_004b3530(int param_1);
int FUN_004b3690(undefined4 param_1,LPCSTR param_2);
MCIERROR FUN_004b3770(byte param_1,undefined4 param_2,undefined4 param_3);
int FUN_004b38b0(void);
int strcmp();

void FUN_004b3a50(void)

{
  char *local_4;
  
  if (DAT_0061b23c != 0) {
  }
  else {
    if (DAT_0061b250 == 1) {
      local_4 = (char *)&DAT_007192c0 + 0xb;
      FUN_004b3690(1,local_4);
    }
    else if (DAT_0061b258 == 1) {
      if (strcmp(&DAT_007191f8,&DAT_007194a0) != 0) {
        if ((DAT_005caf60 == 0x24) || (DAT_005caf60 == 0x25)) {
          FUN_004b3530(0x23,0);
        }
        else if ((DAT_005caf60 >= 0x12) && (DAT_005caf60 <= 0x21)) {
          FUN_004b3530(0x22,0);
        }
        else if (DAT_005caf60 == 0x26) {
          FUN_004810e0();
        }
        else if (DAT_005caf60 == 1) {
          FUN_004b38b0();
        }
        else {
          local_4 = (char *)&DAT_007191f8 + 0xb;
          FUN_004b3530(DAT_005caf60 + 1,9);
        }
      }
    }
    else {
      FUN_004b38b0();
    }
    if (DAT_0061b25c == DAT_005caf60) {
      FUN_004b3770(0,DAT_006e932c,&DAT_007191f8);
    }
  }
}
