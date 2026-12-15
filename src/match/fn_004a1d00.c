// MATCH: exact
// Oracle function at virtual address 0x004a1d00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
int FUN_004a1f20(int param_1,int param_2);
int FUN_0050bbd0(undefined4 param_1,int param_2);

void FUN_004a1d00(void)

{
  struct {
    int original;
    int first;
    int second;
    int next;
    int third;
    int current;
  } frame;

  frame.next = (int)DAT_0067db2c;
  frame.current = (int)DAT_00645d00;
  frame.original = (int)DAT_00645d00;
  DAT_00645d00 = -1;
  frame.next = frame.next + 1;
  if (frame.next == 3) {
    frame.next = 0;
  }
  else if ((frame.next == 2) && ((DAT_0066e508 & 8) == 0)) {
    frame.first = FUN_004a1f20(2,(int)DAT_00638cf0);
    frame.second = FUN_004a1f20(0,(int)DAT_00638cf0);
    frame.third = FUN_004a1f20(1,(int)DAT_00638cf0);
    _asm movsx eax, word ptr DAT_00645d00
    _asm cmp eax, dword ptr [ebp - 0x10]
    _asm je network_candidate_done
    if (((int)DAT_00645d00 != frame.third) &&
        (((*(byte *)(frame.second * 0x606 + 0x514 + DAT_00638ba8) < 8) &&
          (*(byte *)(frame.third * 0x606 + 0x514 + DAT_00638ba8) < 8)) ||
         (8 <= *(byte *)(frame.first * 0x606 + 0x514 + DAT_00638ba8)))) {
      frame.next = 0;
    }
network_candidate_done:
    ;
  }
  frame.next = FUN_0050bbd0((int)DAT_00638cf0,frame.next);
  frame.current = FUN_004a1f20(frame.next,(int)DAT_00638cf0);
  if (frame.current == -1) {
    DAT_00645d00 = (short)frame.original;
  }
  else {
    DAT_00645d00 = (short)frame.current;
    DAT_0067db2c = (short)frame.next;
  }
}
