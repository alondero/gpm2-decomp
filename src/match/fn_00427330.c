// MATCH: exact
// Oracle function at virtual address 0x00427330. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069ec20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb50;
int FUN_004417d0(uint param_1,uint param_2);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);

int FUN_00427330(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5,
                undefined4 param_6,undefined4 param_7)

{
  int local_c[3];
  
  local_c[0] = (uint)(byte)(&DAT_006adb21)[param_1 * 0xae];
  local_c[1] = FUN_004417d0(param_2,param_3) - 1;
  local_c[2] = 1;
  if ((local_c[1] >= 0) && (local_c[1] < 0x4e)) {
    (&DAT_006adb22)[local_c[1] * 0xae] = (&DAT_006adb22)[param_1 * 0xae];
    (&DAT_006adb21)[local_c[1] * 0xae] = (undefined1)local_c[0];
  }
  if ((local_c[2] != 0) && ((((&DAT_0069ec20)[(uint)(byte)(&DAT_006adb22)[param_1 * 0xae] * 4 + local_c[0] * 0xe78] & 4) == 4)
      && (local_c[0] + 0 != param_2)) && ((&DAT_006adb29)[param_1 * 0xae] != '\0')) {
    FUN_00475390(local_c[0],0xe,*(undefined4 *)(&DAT_006adb24 + param_1 * 0xae));
  }
  (&DAT_006adb22)[param_1 * 0xae] = (undefined1)param_3;
  (&DAT_006adb21)[param_1 * 0xae] = (undefined1)param_2;
  *(undefined4 *)(&DAT_006adb24 + param_1 * 0xae) = param_4;
  if ((&DAT_006adb50)[param_1 * 0xae] != '\0') {
    param_7 = 0;
    param_6 = param_7;
  }
  *(undefined4 *)(&DAT_006adb38 + param_1 * 0xae) = param_6;
  *(undefined4 *)(&DAT_006adb3c + param_1 * 0xae) = param_7;
  (&DAT_006adb28)[param_1 * 0xae] = param_5;
  (&DAT_006adb29)[param_1 * 0xae] = param_5;
  return local_c[1];
}
