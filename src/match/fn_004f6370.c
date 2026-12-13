// MATCH: exact
// Oracle function at virtual address 0x004f6370. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char s__s____s_0071b350[];
undefined * FUN_004087b0(int param_1);
undefined4 FUN_0051ef20(int param_1);
int sprintf();
int strcpy();

void FUN_004f6370(char *param_1)

{
  int local_8;
  int mm;
  int jj;
  
  local_8 = (int)DAT_00645d00;
  if (local_8 == -1) {
    LoadStringA(DAT_006f7348,0x2521,&DAT_006dace0,0xff);
    mm = (int)&DAT_006dace0;
    strcpy(param_1,mm);
  }
  else {
    if (DAT_00645fe0 == 0) {
      if (FUN_0051ef20((int)DAT_00645fe2) == 1) {
        local_8 = (int)DAT_00645fe2;
      }
    }
    LoadStringA(DAT_006f7348,0x2521,&DAT_006dace0,0xff);
    jj = (int)&DAT_006dace0;
    sprintf(param_1,s__s____s_0071b350,jj,FUN_004087b0((int)*(short *)(local_8 * 0x606 + 0x22 + DAT_00638ba8)));
  }
}
