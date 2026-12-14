// MATCH: exact
// Oracle function at virtual address 0x0050c600. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00651596;
extern short DAT_00651b0c;
extern char DAT_0066d3b6;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2a;
extern unsigned char DAT_0069eb3b;
int FUN_00407550(void);
int FUN_004112e0(void);
undefined4 FUN_00487130(void);
int FUN_004875c0(void);
int FUN_00489aa0(undefined4 param_1,int param_2);
int FUN_00489dd0(undefined4 param_1,int param_2);
int FUN_004a2100(code *param_1);
int FUN_004a8f30(int param_1);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_0050c940(int param_1,short param_2);
int FUN_0050ca80();

void FUN_0050c600(void)

{
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  DAT_0066d40a = 0;
  DAT_0067db2a = 1;
  if (FUN_004112e0() != 0) {
    FUN_004a2100(FUN_00407550);
  }
  DAT_00651596 = 0x23;
  DAT_00651b0c = DAT_00651596;
  for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
    if (((&DAT_0069eb3b)[*(short *)(local_8 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) &&
        (*(short *)(local_8 * 0x606 + 0x4f4 + DAT_00638ba8) == 9999) &&
        (*(byte *)(local_8 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
      if (!((*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 0x87) &&
            (*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 0x82) &&
            (*(byte *)(local_8 * 0x606 + 0x21 + DAT_00638ba8) < *(byte *)(local_8 * 0x606 + 0x20 + DAT_00638ba8)))) {
      }
      else {
        if (!((*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 8) &&
              (*(short *)(local_8 * 0x606 + 6 + DAT_00638ba8) != 0x85))) {
        }
        else {
      if (!(DAT_0066d3b6 < 2)) {
        FUN_0050ca80(local_8,FUN_00487130(),0);
      }
      if (*(char *)(local_8 * 0x606 + 0x7e + DAT_00638ba8) < '\x05') {
        *(undefined1 *)(local_8 * 0x606 + 0x7e + DAT_00638ba8) = 5;
      }
      FUN_00489aa0(*(undefined1 *)(local_8 * 0x606 + 0x26 + DAT_00638ba8),
                   (int)*(short *)(local_8 * 0x606 + 0x24 + DAT_00638ba8));
      FUN_00489dd0(*(undefined1 *)(local_8 * 0x606 + 0x26 + DAT_00638ba8),
                   (int)*(short *)(local_8 * 0x606 + 0x24 + DAT_00638ba8));
      FUN_0050c940(local_8,local_8 * 6 + 0x14);
        }
      }
    }
  }
  FUN_004a8f30(1);
  FUN_004875c0();
  if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
    local_10 = 8;
    local_c = 0;
    FUN_00506c40(0x1d,0,0xfd,0,&local_10,8);
  }
}
