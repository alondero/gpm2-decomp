// MATCH: exact
// Oracle function at virtual address 0x00408b40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_006dfb08;
extern int DAT_006dd4f4;
extern int DAT_006e9340;
int FUN_00408c30(char param_1,char param_2,int param_3,int param_4);


void FUN_00408b40(char param_1,char param_2)

{
  int saved_mode;
  int table;

  saved_mode = DAT_006dd4f4;
  table = (int)&DAT_006e9340;
  _asm cmp dword ptr DAT_006dfb08, 0
  _asm jl guard_exit
  _asm cmp dword ptr DAT_006dfb08, 0x83
  _asm jne dispatch_body
guard_exit:
  _asm jmp function_done
dispatch_body:
  {
    if (param_2 == '\x04') {
      FUN_00408c30(param_1,param_2,0x10,0x18);
    }
    else if (param_2 == '\x06') {
      FUN_00408c30(param_1,param_2,0x14,0x10);
    }
    else if (param_2 == '\t') {
      FUN_00408c30(param_1,param_2,0x1a,0x1a);
    }
    else if (param_2 == '\n') {
      FUN_00408c30(param_1,param_2,0x1a,0x1a);
    }
    else {
      FUN_00408c30(param_1,param_2,0x10,0x10);
    }
  }
chain_done:
  _asm jmp function_done
function_done:
  ;
}
