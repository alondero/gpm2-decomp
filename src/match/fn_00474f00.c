// MATCH: exact
// Oracle function at virtual address 0x00474f00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069ec14;
extern char DAT_0069ec18;
extern char DAT_0069ec1c;
extern char DAT_0069ec20;
extern char DAT_0069ec2c;
extern char DAT_006adb21;
extern char DAT_006adb22;
extern char DAT_006adb24;
extern char DAT_006adb34;

void FUN_00474f00(uint param_1)

{
  struct {
    int adjusted;
    int index;
    int unused;
    int factor;
  } local;

  local.index = 0;
  local.unused = 0;
  *(undefined4 *)(&DAT_0069ec14 + param_1 * 0xe78) = 0;
  *(undefined4 *)(&DAT_0069ec18 + param_1 * 0xe78) = 0;
  *(undefined4 *)(&DAT_0069ec1c + param_1 * 0xe78) = 0;
  for (; local.index < 0x4e; local.index = local.index + 1) {
    if ((byte)(&DAT_006adb21)[local.index * 0xae] == param_1) {
      local.factor = 0;
      *(undefined4 *)
       (&DAT_0069ec14 +
       (uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
       (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78) = 0;
      if (((&DAT_0069ec20)
           [(uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
            (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78] & 4) == 4) {
        local.factor = 0x1b - (char)(&DAT_006adb34)[local.index * 0xae] * 2;
        local.adjusted = (*(int *)(&DAT_006adb24 + local.index * 0xae) * local.factor) / 100 / 16;
        if (local.adjusted < 10000) {
          local.adjusted = 10000;
        }
        *(int *)(&DAT_0069ec14 +
                (uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
                (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78) =
             *(int *)(&DAT_0069ec14 +
                     (uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
                     (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78) + local.adjusted;
      }
      if (((&DAT_0069ec20)
           [(uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
            (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78] & 2) == 2) {
        local.factor = 7 - (char)(&DAT_006adb34)[local.index * 0xae];
        local.adjusted = (*(int *)(&DAT_006adb24 + local.index * 0xae) * local.factor) / 100 / 16;
        if (local.adjusted < 5000) {
          local.adjusted = 5000;
        }
        *(int *)(&DAT_0069ec14 +
                (uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
                (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78) =
             *(int *)(&DAT_0069ec14 +
                     (uint)(byte)(&DAT_006adb22)[local.index * 0xae] * 4 +
                     (uint)(byte)(&DAT_006adb21)[local.index * 0xae] * 0xe78) + local.adjusted;
      }
    }
  }
  *(int *)(&DAT_0069ec2c + param_1 * 0xe78) =
       (*(int *)(&DAT_0069ec18 + param_1 * 0xe78) * 1) + (*(int *)(&DAT_0069ec14 + param_1 * 0xe78) * 1) +
       *(int *)(&DAT_0069ec1c + param_1 * 0xe78) + 0x3d09;
}
