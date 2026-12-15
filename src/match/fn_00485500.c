// MATCH: exact
// Oracle function at virtual address 0x00485500. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_0066d26a;
extern char DAT_0066d3b2;
extern int DAT_00717610;
extern char DAT_00718788;
char FUN_00403630(int param_1,int param_2,int param_3,int param_4);
int FUN_004805b0(void);
void FUN_0044ead0(int param_1);
int FUN_00484ef0(void);
int FUN_00485690(undefined4 param_1);
undefined4 FUN_00485fc0(int param_1);
int FUN_004875a0(void);
int FUN_004f81f0(int param_1);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_00485500(void)

{
  struct {
    int packettype;
    int packetzero;
    int index;
  } frame;
  
  switch (DAT_00717610) {
  case 1:
    for (frame.index = (int)DAT_0066d26a - 1; frame.index >= 0; frame.index = frame.index - 1) {
      if (FUN_00485fc0(frame.index) != 0) {
        if (FUN_00403630(*(short *)(frame.index * 0x606 + DAT_00638ba8) + -1,
                         *(short *)(frame.index * 0x606 + 2 + DAT_00638ba8) + -1,
                         *(short *)(frame.index * 0x606 + DAT_00638ba8) + 0x11,
                         *(short *)(frame.index * 0x606 + 2 + DAT_00638ba8) + 0xc) != '\0') {
          FUN_00485690(frame.index);
          break;
        }
      }
    }
    break;
    DAT_00718788++;
    if ((int)(char)DAT_00718788 >= 2) {
      DAT_00718788 = 0;
    }
    FUN_00484ef0();
    FUN_0044ead0(0);
    break;
  default:
    DAT_0066d3b2 = 0;
    if (DAT_0057b2ee != 0) {
      frame.packettype = 6;
      frame.packetzero = 0;
      FUN_00506c40(0x1d,0,0xfe,0,&frame.packettype,8);
    }
    FUN_004805b0();
    FUN_004f81f0(0);
    FUN_004875a0();
    break;
  }
}
