// MATCH: exact
// Oracle function at virtual address 0x004e7d60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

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

extern char DAT_005b7980;
extern char DAT_005b7a30;
extern int DAT_005bb144;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_0071ac6c;
extern unsigned char DAT_0071ac70;
extern char DAT_0071ac74;
extern char s_Click_Me_For_A_Cheat__0071afc0[];
int FUN_0040b0a0(void);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_0044fe90(int param_1,int param_2);
int FUN_00450270(int param_1,int param_2);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ce7e0(void);
int FUN_004d21d0(void);
int memcpy();

void FUN_004e7d60(void)

{
  HMENU hh;
  int local_c;
  
  if (DAT_006e8ef0 == '\n') {
    local_c = *(undefined4 *)(&DAT_006e574c + DAT_00715090 * 0x40);
  }
  else {
    local_c = *(undefined4 *)(&DAT_00692f9c + DAT_00717610 * 0x40);
  }
  switch(local_c) {
  case 1:
    if (DAT_0071ac70 != '\0') {
      DAT_0071ac70 = '\0';
      DAT_0071ac6c = DAT_0071ac74;
      memcpy(&DAT_005b7980,&DAT_005b7a30,0xae);
    }
    FUN_00450270(0,0);
    if (DAT_00645d02 == 0) {
      FUN_0040b0a0();
    }
    else if (DAT_00645d02 == 10) {
      FUN_004c3df0();
    }
    else {
      FUN_004ce7e0();
    }
    break;
  case 2:
    DAT_0069c994 = DAT_0069c994 + 1;
    if (*(short *)(DAT_005bb144 + 0x3660) + -1 == DAT_0069c994) {
      FUN_0044fe20(2,0);
    }
    FUN_0044fe90(3,0);
    FUN_0044ead0(0);
    break;
  case 3:
    DAT_0069c994 = DAT_0069c994 + -1;
    if (DAT_0069c994 == 0) {
      FUN_0044fe20(3,0);
    }
    FUN_0044fe90(2,0);
    FUN_0044ead0(0);
    break;
  case 4:
    hh = GetSystemMenu(DAT_006e932c,0);
    AppendMenuA(hh,0x800,100,(LPCSTR)0x0);
    AppendMenuA(hh,0,100,s_Click_Me_For_A_Cheat__0071afc0);
    break;
  case 5:
    FUN_004d21d0();
    break;
  default:
    FUN_00450ad0();
    break;
  }
}
