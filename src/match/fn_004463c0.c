// MATCH: exact
// Oracle function at virtual address 0x004463c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _stricmp _stricmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _stricmp
#undef strcpy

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

extern unsigned char DAT_00690a10;
extern unsigned char DAT_00690aa6;
extern unsigned char DAT_00690ad8;
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_007172f8;
extern int DAT_00717610;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_flitest_007172e8[];
extern char s_flitest_007172f0[];
int FUN_00406e20(int param_1);
int FUN_0040b0a0(void);
int FUN_00430b50(void);
int FUN_0043b8a0(void);
int FUN_0043c3a0(void);
int FUN_0043d810(void);
int FUN_00446550(void);
int FUN_00449e00();
int FUN_00449e50(void);
int FUN_0046f7d0(int param_1,int param_2);
undefined4 FUN_004ed300(char *param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5, uint param_6,undefined4 param_7);
int _stricmp();
int strcpy();

void FUN_004463c0(void)

{
  strcpy(&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,(char *)&DAT_00690a10 + 0x96);
  strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],(char *)&DAT_00690a10 + 0xc8);
  switch(DAT_00717610) {
  case 0:
    break;
  case -1:
    FUN_0046f7d0(3,4);
    break;
  case 1:
    FUN_00406e20(4);
    FUN_0043c3a0();
    FUN_00430b50();
    FUN_0040b0a0();
    break;
  case 2:
    FUN_00406e20(4);
    FUN_0043b8a0();
    break;
  case 5:
    if (_stricmp(&DAT_0069e0f0,s_flitest_007172e8) == 0) {
      FUN_00449e00();
    }
    else {
      DAT_0069c994 = 0;
      DAT_0069c998 = 2;
      FUN_00406e20(4);
      FUN_0043d810();
    }
    break;
  case 6:
    if (_stricmp(&DAT_0069e0f0,s_flitest_007172f0) == 0) {
      FUN_004ed300(PTR_s_Flavio_Briatore_0071d168,&DAT_007172f8,10,0x9b,0x7e,0,(void *)FUN_00449e50);
    }
    else {
      FUN_00406e20(4);
      FUN_00446550();
    }
    break;
  }
}
