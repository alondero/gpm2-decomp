// MATCH: exact
// Oracle function at virtual address 0x004f64d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645d00;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern unsigned char DAT_0066dc37;
extern unsigned int DAT_00715078;
int FUN_004f6460(void);
int FUN_004f6650(void);

void FUN_004f64d0(void)

{
  int iVar1;
  int local_c;
  int iVar2;
  
  switch (DAT_00715078) {
  case 0x25:
    if (DAT_00645fe0 != 0) {
      DAT_00645fe2 = DAT_00645d00;
    }
    DAT_00645fe0 = 0;
    iVar1 = (int)DAT_00645fe2;
    local_c = iVar1;
    do {
      iVar1 = iVar1 + 1;
      if (iVar1 >= 39) {
        iVar1 = 0;
      }
      if (*(byte *)(iVar1 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) {
        break;
      }
    } while (local_c != iVar1);
    FUN_004f6460();
    FUN_004f6650();
    break;
  case 0x27:
    if (DAT_00645fe0 != 0) {
      DAT_00645fe2 = DAT_00645d00;
    }
    DAT_00645fe0 = 0;
    iVar1 = (int)DAT_00645fe2;
    local_c = iVar1;
    do {
      iVar2 = iVar1;
      iVar1 = iVar1 + -1;
      if (iVar2 <= 0) {
        iVar1 = 0x26;
      }
      if (*(byte *)(iVar1 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) {
        break;
      }
    } while (local_c != iVar1);
    FUN_004f6460();
    FUN_004f6650();
    break;
  }
}
