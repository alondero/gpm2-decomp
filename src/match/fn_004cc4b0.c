// MATCH: exact
// Oracle function at virtual address 0x004cc4b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069ef16;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
int FUN_0042ae40(int param_1,int param_2);
uint FUN_0042ae80(int param_1,int param_2);
undefined * FUN_0042aef0(int param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_004cc8c0(int param_1,int param_2);

void FUN_004cc4b0(void)

{
  struct frame {
    int local_28c;
    undefined4 auStack_288 [78];
    int local_150;
    int local_14c;
    int local_148;
    undefined4 auStack_144 [78];
    int local_c;
    int local_8;
  } f;
  
  f.local_c = 0;
  f.local_148 = 0;
  for (f.local_c = 0; f.local_c < 0x4e; f.local_c = f.local_c + 1) {
    f.auStack_144[f.local_c] = 0;
    --(&DAT_006adb29)[f.local_c * 0xae];
    if ((&DAT_006adb29)[f.local_c * 0xae] == '\0') {
      f.auStack_288[f.local_c] = 1;
      (&DAT_006adb21)[f.local_c * 0xae] = 0xe;
    }
    else {
      f.auStack_288[f.local_c] = 0;
    }
  }
  for (f.local_28c = 0; f.local_28c < 0xd; f.local_28c = f.local_28c + 1) {
    if ((&DAT_0069eb3b)[f.local_28c * 0xe78] != '\x02') {
      for (f.local_148 = 0; f.local_148 < 3; f.local_148 = f.local_148 + 1) {
        if (FUN_0042ae40(f.local_28c,f.local_148) != 0) {
          --*(short *)(&DAT_0069ef16 + (f.local_148 + 4) * 0x34 + f.local_28c * 0xe78);
        }
      }
    }
  }
  for (f.local_28c = 0; f.local_28c < 0xd; f.local_28c = f.local_28c + 1) {
    if ((&DAT_0069eb3b)[f.local_28c * 0xe78] != '\x02') {
      for (f.local_148 = 0; f.local_148 < 3; f.local_148 = f.local_148 + 1) {
        f.local_150 = FUN_004417d0(f.local_28c,f.local_148);
        _asm cmp dword ptr [ebp - 0x14c], 0
        _asm je set_local150_one
        if ((&DAT_006adb29)[(f.local_150 + -1) * 0xae] != '\0') {
          f.local_150 = 0;
          goto join_local150;
        }
join_local150:
        goto local150_ready;
set_local150_one:
        f.local_150 = 1;
local150_ready:
        if ((f.local_150 != 0) && (FUN_0042ae40(f.local_28c,f.local_148) != 0)) {
          f.local_14c = FUN_0042aef0(f.local_28c,f.local_148);
          f.local_8 = FUN_0042ae80(f.local_28c,f.local_148);
          if ((&DAT_006adb21)[f.local_8 * 0xae] == '\x0e') {
            (&DAT_006adb21)[f.local_8 * 0xae] = (undefined1)f.local_28c;
            (&DAT_006adb22)[f.local_8 * 0xae] = (undefined1)f.local_148;
            *(undefined4 *)(&DAT_006adb24 + f.local_8 * 0xae) = *(undefined4 *)(f.local_14c + 2);
            *(undefined4 *)(&DAT_006adb38 + f.local_8 * 0xae) = *(undefined4 *)(f.local_14c + 8);
            *(undefined4 *)(&DAT_006adb3c + f.local_8 * 0xae) = *(undefined4 *)(f.local_14c + 0xc);
            (&DAT_006adb28)[f.local_8 * 0xae] = *(undefined1 *)(f.local_14c + 6);
            (&DAT_006adb29)[f.local_8 * 0xae] = (&DAT_006adb28)[f.local_8 * 0xae];
            *(undefined1 *)(f.local_14c + 0x30) = 0;
            goto inner_continue;
          }
        }
inner_continue:
        ;
      }
    }
  }
  FUN_004cc8c0(0,0xc);
}
