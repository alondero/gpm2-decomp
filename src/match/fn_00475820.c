// MATCH: exact
// Oracle function at virtual address 0x00475820. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069ec10;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00462980(void);
int FUN_00475730(void);
int FUN_00476b50(void);
int FUN_00477e70(void);

void FUN_00475820(int param_1)

{
  int iVar1;
  int iVar2;

  DAT_006dd4f8 = 0xb;
  FUN_00475730();
  switch (param_1) {
  case 0:
    FUN_00477e70();
    break;
  case 1:
    FUN_00462980();
    break;
  case 2:
    _asm movsx eax, word ptr DAT_006dc7e0
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*8]
    _asm lea eax, [ecx + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm add eax, ecx
    _asm mov al, byte ptr DAT_0069ec10[eax*4]
    _asm and eax, 0xff
    _asm test eax, eax
    _asm jle track_menu_case_else
    LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
    iVar1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1edd,&DAT_006dace0,0xff);
    iVar2 = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c,iVar2,iVar1,0);
    _asm jmp track_menu_case_done
track_menu_case_else:
    FUN_00476b50();
track_menu_case_done:
    ;
    break;
  }
}
