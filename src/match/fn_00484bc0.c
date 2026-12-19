// MATCH: exact
// Oracle function at virtual address 0x00484bc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern unsigned int DAT_0058abe0;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00690a10;
extern unsigned int DAT_00695f00;
extern char DAT_006e8ef0;
extern unsigned char DAT_00718880;
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1,int param_2);
int FUN_00451620(int param_1,int param_2);
int FUN_00481250(void);
undefined4 FUN_0051ef20(int param_1);
int sprintf();

void FUN_00484bc0(int param_1)

{
  struct {
    int local_10;
    int iVar1;
    undefined4 uVar2;
  } s;
  
  s.local_10 = 0;
  if ((DAT_006e8ef0 == 0xb) && (DAT_00695f00 == (uint)FUN_00481250) && (DAT_0058abe0 == (uint)FUN_00481250)){
    goto body;
  }
  goto end;
body:
    for (; s.local_10 < 4; s.local_10 = s.local_10 + 1) {
      s.iVar1 = FUN_0044ff50(s.local_10 + 0x37);
      s.uVar2 = FUN_0044ff50(s.local_10 + 0x50);
      sprintf(&DAT_00690a10 + s.iVar1 * 0x32,(char *)&DAT_00718880,(uint)*(byte *)((s.local_10 | 0) + param_1 * 0x606 + 0x5e + DAT_00638ba8));
      if ((FUN_0051ef20(param_1) == 0) || (8 <= (int)(uint)*(byte *)(param_1 * 0x606 + 0x514 + DAT_00638ba8))) {
        FUN_00450010(s.uVar2);
        FUN_00450010(s.iVar1);
        FUN_00451620(s.iVar1,0);
      }
      else {
        if (*(byte *)((s.local_10 | 0) + param_1 * 0x606 + 0x5e + DAT_00638ba8) == 0xff) {
          FUN_00450270(s.uVar2,0);
          FUN_00450010(s.iVar1);
          FUN_00451620(s.iVar1,0);
        }
        else {
          FUN_00450010(s.uVar2);
          FUN_00450270(s.iVar1,0);
          FUN_0044eb90(s.iVar1,4);
        }
      }
    }
end:;
}
