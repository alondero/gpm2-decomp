// MATCH: exact
// Oracle function at virtual address 0x004d0300. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern int DAT_0069c994;
extern char DAT_0069def6;
extern char DAT_0069eb33;
extern char DAT_0069eb35;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_00719a00;
extern char s_resulcar_edy_007199f0[];
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004d04d0(void);
int FUN_004d0cc0(void);

void FUN_004d0300(void)

{
  struct {
    char *second;
    char *first;
    int dead14;
    int row;
    int y;
    int dead8;
    int flag;
  } s;
  
  s.dead8 = 0;
  s.dead14 = 0;
  s.y = 0x8f;
  s.flag = 0;
  FUN_00403460(s_resulcar_edy_007199f0,DAT_006f7344,0xf00,
               (&DAT_0069eb33)[DAT_006dc7e0 * 0xe78]);
  DAT_0069c994 = 0;
  FUN_0044e0e0(FUN_004d04d0,FUN_004d0cc0,FUN_00407550);
  FUN_0044e240(1,&DAT_00719a00,0x23a,0x199,0,0x400d,0,1,0);
  if (*(int *)(&DAT_0069def6 + (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20) == 0) {
    s.flag = 1;
  }
  for (s.row = 0; s.row < 3; s.row = s.row + 1) {
    LoadStringA(DAT_006f7348,0x26e9,&DAT_006dace0,0xff);
    s.first = &DAT_006dace0;
    FUN_0044e240(s.row,s.first,0x10e,s.y,3,0,0,0,0);
    LoadStringA(DAT_006f7348,0x26e8,&DAT_006dace0,0xff);
    s.second = &DAT_006dace0;
    FUN_0044e240(s.row,s.second,0x10e,s.y + 0x20,3,0,0,0,0);
    if (s.flag != 0) {
      FUN_00450010(DAT_0071760c + -1);
    }
    s.y = s.y + 0x48;
  }
  if (DAT_00645d02 != 10) {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
}
