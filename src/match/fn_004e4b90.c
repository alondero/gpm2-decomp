// MATCH: partial (masked 97.5%, 6 differ)
// Oracle function at virtual address 0x004e4b90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define fclose fclose_hidden
#define fopen fopen_hidden
#define fprintf fprintf_hidden
#include <windows.h>
#include <stdio.h>
#undef fclose
#undef fopen
#undef fprintf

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

extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb88;
extern char DAT_0071aad0;
extern char s_CARS_IN_RACE_0071ab3c[];
extern char s_DRIVERS_0071aae0[];
extern char s_No_One_0071ab68[];
extern char s_No_team_0071aaec[];
extern char s___2d__20s__20s____2d__0071ab4c[];
extern char s___2d__20s__20s____2d__0071ab70[];
extern char s___2d__20s__20s____2d____2d_0071aaf4[];
extern char s___2d__20s__20s____2d____2d_0071ab18[];
extern char s_stats_txt_0071aad4[];
undefined * FUN_004087b0(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
int fclose();
int fopen();
int fprintf();

void FUN_004e4b90(void)

{
  FILE *_File;
  int iVar2;
  int local_10;
  
  local_10 = 0;
  _File = fopen(s_stats_txt_0071aad4,&DAT_0071aad0);
  fprintf(_File,s_DRIVERS_0071aae0);
  for (local_10 = 0; local_10 < 0x4e; local_10 = local_10 + 1) {
    if ((byte)(&DAT_006adb21)[local_10 * 0xae] >= 0xe) {
      fprintf(_File,s___2d__20s__20s____2d____2d_0071aaf4,local_10,
              FUN_004087b0(local_10,s_No_team_0071aaec,(&DAT_006adb21)[local_10 * 0xae],
                           (&DAT_006adb88)[local_10 * 0xae]));
    }
    else {
      fprintf(_File,s___2d__20s__20s____2d____2d_0071ab18,local_10,
              FUN_004087b0(local_10,&DAT_0069e0f0 +
                                    (uint)(byte)(&DAT_0069eb30)
                                                [(uint)(byte)(&DAT_006adb21)[local_10 * 0xae] *
                                                 0xe78] * 0x14,(&DAT_006adb21)[local_10 * 0xae],
                           (&DAT_006adb88)[local_10 * 0xae]));
    }
  }
  fprintf(_File,s_CARS_IN_RACE_0071ab3c);
  for (local_10 = 0; local_10 < 0x2a; local_10 = local_10 + 1) {
    iVar2 = FUN_004417d0(local_10 / 3,local_10 % 3) + -1;
    if (iVar2 >= 0) {
      fprintf(_File,s___2d__20s__20s____2d__0071ab4c,local_10,
              FUN_004087b0(iVar2,&DAT_0069e0f0 +
                                 (uint)(byte)(&DAT_0069eb30)
                                             [(uint)(byte)(&DAT_006adb21)[iVar2 * 0xae] * 0xe78] *
                                 0x14,(&DAT_006adb21)[iVar2 * 0xae]));
    }
    else {
      fprintf(_File,s___2d__20s__20s____2d__0071ab70,local_10,s_No_One_0071ab68,
              &DAT_0069e0f0 +
              (uint)(byte)(&DAT_0069eb30)[(uint)(byte)(&DAT_006adb21)[iVar2 * 0xae] * 0xe78] * 0x14,
              (uint)(byte)(&DAT_006adb21)[iVar2 * 0xae]);
    }
  }
  fclose(_File);
}
