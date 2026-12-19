// MATCH: exact
// Oracle function at virtual address 0x0043bcf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_00697439;
extern unsigned short DAT_00716250;
extern unsigned char DAT_00717040;
extern unsigned int DAT_00717610;
extern unsigned short _DAT_00716252;
extern unsigned short _DAT_00716254;
int FUN_0040b0a0(void);
int FUN_004499a0(undefined4 param_1);
int FUN_004ac150(int param_1,char *param_2);
int FUN_004b4010();


void FUN_0043bcf0(void)

{
  
  _DAT_00716254 = 10;
  switch(DAT_00717610) {
  case 1:
    DAT_00716250 = 0;
    _DAT_00716252 = 0x1a;
    _DAT_00716254 = 10;
    FUN_004499a0(0);
    break;
  case 2:
    FUN_004499a0(1);
    if (0) {
      DAT_0066d40a = 1;
      FUN_004b4010(0x45,0,4,10,3,0,0);
    }
    break;
  case 3:
    _DAT_00716254 = 3;
    FUN_004499a0(2);
    break;
  case 5:
    if (FUN_004ac150(8,&DAT_00717040) == 0) {
      DAT_00697439 = 0;
      if (DAT_0066dc37 != '\0') {
      }
      else {
        FUN_0040b0a0();
      }
    }
    break;
  case 4:
    _DAT_00716254 = 10;
    FUN_004499a0(3);
    break;
  }
}
