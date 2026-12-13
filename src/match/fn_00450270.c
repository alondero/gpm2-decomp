// MATCH: exact
// Oracle function at virtual address 0x00450270. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_00692fac;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e5730;
extern char DAT_006e575c;
extern char DAT_006e8ef0;
int FUN_00406830(int param_1,byte param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044eb90(int param_1,uint param_2);

void FUN_00450270(int param_1,int param_2)

{
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_c = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  local_10 = *(int *)(&DAT_00692f78 + param_1 * 0x40);
  local_8 = *(int *)(&DAT_00692f7c + param_1 * 0x40) - local_c;
  local_14 = *(int *)(&DAT_00692f80 + param_1 * 0x40) - local_10;
  if (DAT_006e8ef0 == '\n') {
    local_c = (&DAT_006e5724)[param_1 * 0x10];
    local_10 = (&DAT_006e5728)[param_1 * 0x10];
    local_8 = (&DAT_006e572c)[param_1 * 0x10] - local_c;
    local_14 = *(int *)(&DAT_006e5730 + param_1 * 0x40) - local_10;
    *(uint *)(&DAT_006e575c + param_1 * 0x40) =
         *(uint *)(&DAT_006e575c + param_1 * 0x40) & 0xfffffffe;
    FUN_00406830(param_1,4);
  }
  else {
    *(uint *)(&DAT_00692fac + param_1 * 0x40) =
         *(uint *)(&DAT_00692fac + param_1 * 0x40) & 0xfffffffe;
    FUN_0044eb90(param_1,4);
  }
  if (param_2 != 0) {
    FUN_0044d6a0(local_c,local_10,local_8,local_14 + 2);
  }
}
