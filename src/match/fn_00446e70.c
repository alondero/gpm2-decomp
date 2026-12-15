// MATCH: exact
// Oracle function at virtual address 0x00446e70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern char DAT_0069f2a4;
extern int DAT_006be744;
extern int DAT_006e8eec;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
int FUN_0040b0a0(void);
int FUN_0043b8a0(void);
int FUN_0043c3a0(void);
int FUN_00446ac0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_00446d90(int param_1);

void FUN_00446e70(void)

{
  int old;
  
  switch (DAT_00715090) {
  case 0:
    DAT_0069f2a4 = (char)(DAT_0069c994 + 1);
    FUN_00406e20(4);
    FUN_0043c3a0();
    FUN_0040b0a0();
    break;
  case 1:
    FUN_00406e20(4);
    FUN_0043b8a0();
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
    if (DAT_00715090 + -2 != DAT_0069c994) {
      old = DAT_0069c994;
      DAT_0069c994 = DAT_00715090 + -2;
      FUN_00446ac0(DAT_006e8eec + 0x14,old * 0x23 + DAT_006be744 + 0x37,3,0,1,old,1);
      FUN_00446ac0(DAT_006e8eec + 0x14,DAT_0069c994 * 0x23 + DAT_006be744 + 0x37,3,1,1,DAT_0069c994,
                   1);
      FUN_00446d90(1);
    }
    break;
  case 7:
    DAT_00715090 = DAT_0069c994 + 2;
    DAT_00715090++;
    if (6 < DAT_00715090) {
      DAT_00715090 = 2;
    }
    FUN_00446e70();
    break;
  }
}
