// MATCH: exact
// Oracle function at virtual address 0x0047a060. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0067dc70;
extern unsigned char DAT_0069ed20;
extern unsigned char DAT_00717f90;
extern unsigned char DAT_00717fe8;
extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0047a1a0(int param_1,undefined4 param_2,undefined4 param_3);

void FUN_0047a060(unsigned int param_1,int param_2,int param_3,uint param_4,int param_5)

{
  int local_c;
  int local_8;
  
  if (param_4 == 0xffffffff) {
    local_8 = (uint)(byte)(&DAT_0069ed20)[param_1 * 0xe78 + param_3];
  }
  else {
    local_8 = param_4;
  }
  if (local_8 == 0xff) {
  }
  else {
    local_c = *(int *)(&DAT_00717f90 + param_3 * 4);
    switch (param_2) {
    case 0:
      break;
    case 1:
      local_c = local_c + 0xd7;
      break;
    case 2:
      local_c = local_c + 0x1ae;
      break;
    }
    FUN_0047a1a0(param_3,local_8,&DAT_0067dc70);
    FUN_004091c0(0,local_c,*(undefined4 *)(&DAT_00717fe8 + param_3 * 4),
                 *(undefined4 *)(&DAT_00718040 + param_3 * 4),
                 *(undefined4 *)(&DAT_00718098 + param_3 * 4),&DAT_0067dc70);
    if (param_5 != 0) {
      FUN_0044d6a0(local_c,*(undefined4 *)(&DAT_00717fe8 + param_3 * 4),
                   *(undefined4 *)(&DAT_00718040 + param_3 * 4),
                   *(undefined4 *)(&DAT_00718098 + param_3 * 4));
    }
  }
}
