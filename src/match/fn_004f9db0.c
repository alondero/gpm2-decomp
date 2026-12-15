// MATCH: exact
// Oracle function at virtual address 0x004f9db0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0058a600;
extern int DAT_00638ba8;
extern char DAT_006adb8b;
extern char DAT_006b47fa;
extern unsigned char DAT_006b4808;
extern short DAT_006dc7e0;
int FUN_004417d0(uint param_1,uint param_2);

int FUN_004f9db0(int param_1)

{
  struct {
    int loop;
    int candidate;
    int result;
  } frame;
  
  frame.loop = 0;
  for (frame.loop = 1; frame.loop < 4; frame.loop++) {
    frame.candidate = frame.loop + param_1;
    if (2 < frame.candidate) {
      frame.candidate = frame.candidate + -3;
    }
    frame.result = FUN_004417d0((int)DAT_006dc7e0,frame.candidate);
    if (frame.result == 0) goto loop_end;
    if ((((&DAT_006adb8b)[(frame.result + -1) * 0xae] == 0) &&
        (*(short *)(&DAT_006b47fa + frame.candidate * 0x90 + DAT_006dc7e0 * 0x1b0) >= 0)) &&
       ((&DAT_006b4808)[frame.candidate * 0x90 + DAT_006dc7e0 * 0x1b0] != 0)) {
      *(undefined1 *)((DAT_0058a600 * 3 + frame.candidate) * 0x606 + 0x514 + DAT_00638ba8) = 1;
      *(undefined2 *)((DAT_0058a600 * 3 + frame.candidate) * 0x606 + 6 + DAT_00638ba8) = 8;
      return frame.candidate;
    }
loop_end:
    ;
  }
  return -1;
}
