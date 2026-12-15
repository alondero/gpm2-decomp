// MATCH: exact
// Oracle function at virtual address 0x00531890. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_00508fc0(undefined4 param_1,void *param_2,size_t param_3,int param_4);
int FUN_0051ef20(int param_1);

void FUN_00531890(int param_1,undefined4 param_2)

{
  struct {
    uint loop;
    char count;
    char type;
    byte payload[154];
    byte *out;
  } frame;
  
  frame.out = frame.payload;
  frame.count = 0;
  if (param_1 == 2) {
    frame.type = 1;
  }
  else {
    frame.type = (undefined1)param_1;
  }
  for (frame.loop = 0; (int)frame.loop < 0x27; frame.loop = frame.loop + 1) {
    if ((((FUN_0051ef20(frame.loop) != 0) &&
         (*(byte *)(frame.loop * 0x606 + 0x18 + DAT_00638ba8) == 0)) ||
        (frame.loop == 0)) || (frame.loop == 0x10)) {
      *frame.out = *(byte *)(frame.loop * 0x606 + 10 + DAT_00638ba8) | (byte)((frame.loop & 0xf) << 4);
      frame.out = frame.out + 1;
      *frame.out = (byte)((int)*(short *)(frame.loop * 0x606 + DAT_00638ba8) / 3);
      frame.out = frame.out + 1;
      *frame.out = (byte)((int)*(short *)(frame.loop * 0x606 + 2 + DAT_00638ba8) / 2);
      frame.out = frame.out + 1;
      if ((FUN_0051ef20(frame.loop) != 0) &&
         (*(byte *)(frame.loop * 0x606 + 0x18 + DAT_00638ba8) == 0)) {
        *frame.out = *(byte *)(frame.loop * 0x606 + 6 + DAT_00638ba8);
        frame.out = frame.out + 1;
      }
      else {
        *frame.out = 0x8d;
        frame.out = frame.out + 1;
      }
      frame.count++;
    }
  }
  if ((DAT_0057b2ee == 99) || (DAT_0057b2ee == 1)) {
    FUN_00508fc0(0x4c,&frame.count,(int)frame.out - (int)&frame.count,1);
  }
  else if (param_1 == 2) {
    FUN_00506c40(0x8a,0,param_2,0,&frame.count,(int)frame.out - (int)&frame.count);
  }
  else {
    FUN_00506c40(0x4c,0,param_2,0,&frame.count,(int)frame.out - (int)&frame.count);
  }
}
