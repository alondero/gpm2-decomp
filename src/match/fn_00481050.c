// MATCH: exact
// Oracle function at virtual address 0x00481050. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_005caf60;
extern unsigned short DAT_0066e508;
extern unsigned short DAT_006b4754;
extern unsigned int DAT_007191ec;
int FUN_004810e0(void);

void FUN_00481050(void)

{
  _asm cmp dword ptr DAT_005caf60, 0x27
  _asm jl check_focus_flag
  _asm cmp dword ptr DAT_005caf60, 0x2e
  _asm jle race_bit
check_focus_flag:
  _asm cmp dword ptr DAT_007191ec, 0
  _asm je test_helper_bit
race_bit:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_006b4754
  _asm test ah, 1
  _asm jne range_test
test_helper_bit:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je helper_call
  _asm jmp helper_done_jump
helper_call:
  FUN_004810e0();
helper_done_jump:
  _asm jmp all_done
range_test:
  _asm cmp dword ptr DAT_005caf60, 0x27
  _asm jl all_done
  _asm cmp dword ptr DAT_005caf60, 0x2e
  _asm jg all_done
  FUN_004810e0();
all_done:
  ;
}
