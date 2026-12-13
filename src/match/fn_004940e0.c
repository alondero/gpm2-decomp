// MATCH: partial
// Oracle function at virtual address 0x004940e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern unsigned char DAT_00638d00;
extern unsigned char DAT_0063c3b0;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
undefined4 FUN_0051ef20(int param_1);

undefined4 FUN_004940e0(unsigned int param_1)

{
  int uVar2;
  int local_c;
  int local_8;
  
  if ((FUN_0051ef20(param_1) != 0) && (*(byte *)(param_1 * 0x606 + 0x18 + DAT_00638ba8) == '\0')) {
    local_8 = (uint)(byte)(&DAT_0069eb33)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]
              * 0x10 + (int)*(short *)(param_1 * 0x606 + 10 + DAT_00638ba8);
    if ((DAT_0066e508 & 0x10) != 0) {
      if (*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) != DAT_00638cf0) {
        local_c = 0;
        local_8 = *(short *)(param_1 * 0x606 + 10 + DAT_00638ba8) + 0x50;
        if ((DAT_0057b2ee != 0) &&
           ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')) {
          local_c = 4;
        }
      }
      else {
        local_c = *(byte *)(param_1 * 0x606 + 0x26 + DAT_00638ba8) + 1;
      }
    }
    if ((*(ushort *)(param_1 * 0x606 + 4 + DAT_00638ba8) & 3) != 0) {
      FUN_004091c0(local_8,(int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                   (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),8,8,&DAT_00638d00);
    }
    else {
      FUN_004091c0(local_8,(int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                   (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),8,8,&DAT_0063c3b0);
    }
    if ((DAT_0066e508 & 0x10) != 0) {
      switch(local_c) {
      case 1:
        FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                     (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                     *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                     *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7,0xe0,0xe0,0);
        break;
      case 2:
        FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                     (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                     *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                     *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7,0xdc,0xdc,0);
        break;
      case 3:
        FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                     (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                     *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                     *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7,0xb,0xb,0);
        break;
      case 4:
        FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                     (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                     *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                     *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7,0x16,0x16,0);
        break;
      }
    }
    return 1;
  }
  else {
    uVar2 = 0;
  }
}
