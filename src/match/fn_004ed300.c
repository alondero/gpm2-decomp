// MATCH: exact
// Oracle function at virtual address 0x004ed300. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#define _stricmp _stricmp_hidden
#include <windows.h>
#undef WinGSetDIBColorTable
#undef _stricmp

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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_005b03d8;
extern short DAT_005b03dc;
extern unsigned int DAT_005b03ec;
extern unsigned char DAT_005b03f0;
extern char DAT_005b03f6;
extern unsigned short DAT_005b03f8;
extern unsigned short DAT_005b03fa;
extern unsigned int DAT_005b047c;
extern unsigned int DAT_005b0480;
extern unsigned int DAT_005b04ac;
extern unsigned int DAT_005b04b0;
extern unsigned int DAT_005b04b8;
extern int DAT_005b04c4;
extern unsigned char DAT_005b04d0;
extern unsigned int DAT_005b08d0;
extern unsigned int DAT_005b08d4;
extern unsigned int DAT_005b08dc;
extern unsigned int DAT_005b0a84;
extern unsigned int DAT_006dacd0;
extern unsigned int DAT_0071b1cc;
extern unsigned short _DAT_005b0478;
extern unsigned short _DAT_005b047a;
extern unsigned int _DAT_005b04b4;
extern unsigned int _DAT_005b04bc;
extern char s_flis_6b_fli_0071b1d0[];
int FUN_004ed4e0(void);
int FUN_004edbb0(int param_1,char *param_2);
int FUN_004edd10(int param_1);
int FUN_004eded0(void);
int FUN_004ee2b0(char *param_1);
undefined4 FUN_004ee970(undefined4 param_1);
int __stdcall WinGSetDIBColorTable(int, int, int, int);
int _stricmp();


undefined4
FUN_004ed300(char *param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
            uint param_6,undefined4 param_7)

{
  int iVar1;
  
  FUN_004edd10(0);
  DAT_005b047c = param_7;
  _DAT_005b04b4 = 0;
  DAT_005b03ec = 0;
  _DAT_005b04bc = param_6;
  iVar1 = FUN_004edbb0(&DAT_005b03f0,param_1);
  if ((iVar1 >= 0) && (0 < FUN_004ee2b0(param_2))) {
    if (FUN_004ee970(&DAT_005b04d0) == 0) {
      FUN_004edd10(1);
      return 0;
    }
    WinGSetDIBColorTable(DAT_006dacd0,0,0x100,&DAT_005b04d0);
    if ((param_6 & 0x200) != 0) {
      _DAT_005b0478 = 0;
      _DAT_005b047a = 0;
      DAT_005b04b8 = 0xa0;
      DAT_005b04c4 = 0x82;
    }
    else {
      DAT_005b04b8 = param_4;
      DAT_005b04c4 = param_5;
      _DAT_005b0478 = 0;
      _DAT_005b047a = 0;
    }
    DAT_005b04b0 = 0;
    DAT_005b08d4 = 0;
    DAT_005b03d8 = DAT_005b0480;
    DAT_005b08d0 = (uint)DAT_005b03f8;
    DAT_005b0a84 = (uint)DAT_005b03fa;
    DAT_0071b1cc = &DAT_005b03f0;
    DAT_005b08dc = (uint)*(ushort *)((char *)DAT_0071b1cc + 6);
    if (_stricmp(param_1,s_flis_6b_fli_0071b1d0) == 0) {
      DAT_005b08dc = 0x27;
    }
    DAT_005b04ac = 1;
    FUN_004eded0();
    DAT_005b03dc = (undefined2)(1000 / (int)param_3);
    if (FUN_004ed4e0() == 1) {
      return 1;
    }
  }
  return 0;
}
