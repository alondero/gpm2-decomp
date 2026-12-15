// MATCH: exact
// Oracle function at virtual address 0x004c0ca0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
int FUN_004417d0(uint param_1,uint param_2);

void FUN_004c0ca0(void)

{
  struct {
    int loop;
    int first;
    int second;
  } frame;
  
  for (frame.loop = 0; frame.loop < 0xd; frame.loop = frame.loop + 1) {
    if ((&DAT_0069eb3b)[frame.loop * 0xe78] == '\0') {
      frame.first = FUN_004417d0(frame.loop,2) + -1;
      if (0 <= frame.first) {
        frame.second = FUN_004417d0(frame.loop,1) + -1;
        if ((0 <= frame.second) &&
           (*(uint *)(&DAT_006adb24 + frame.second * 0xae) < *(uint *)(&DAT_006adb24 + frame.first * 0xae))) {
          (&DAT_006adb22)[frame.second * 0xae] = 2;
          (&DAT_006adb22)[frame.first * 0xae] = 1;
        }
      }
      frame.first = FUN_004417d0(frame.loop,1) + -1;
      if (0 <= frame.first) {
        frame.second = FUN_004417d0(frame.loop,0) + -1;
        if ((0 <= frame.second) &&
           (*(uint *)(&DAT_006adb24 + frame.second * 0xae) < *(uint *)(&DAT_006adb24 + frame.first * 0xae))) {
          (&DAT_006adb22)[frame.second * 0xae] = 1;
          (&DAT_006adb22)[frame.first * 0xae] = 0;
        }
      }
      frame.first = FUN_004417d0(frame.loop,2) + -1;
      if (0 <= frame.first) {
        frame.second = FUN_004417d0(frame.loop,1) + -1;
        if ((0 <= frame.second) &&
           (*(uint *)(&DAT_006adb24 + frame.second * 0xae) < *(uint *)(&DAT_006adb24 + frame.first * 0xae))) {
          (&DAT_006adb22)[frame.second * 0xae] = 2;
          (&DAT_006adb22)[frame.first * 0xae] = 1;
        }
      }
    }
  }
  for (frame.second = 0; frame.second < 0x4e; frame.second = frame.second + 1) {
    if ((((0x30 < (byte)(&DAT_006adb28)[frame.second * 0xae]) ||
        ((byte)(&DAT_006adb28)[frame.second * 0xae] < 0)) ||
       (0x30 < (byte)(&DAT_006adb29)[frame.second * 0xae])) ||
       ((byte)(&DAT_006adb29)[frame.second * 0xae] < 0)) {
      (&DAT_006adb29)[frame.second * 0xae] = 0x30;
      (&DAT_006adb28)[frame.second * 0xae] = (&DAT_006adb29)[frame.second * 0xae];
    }
  }
}
