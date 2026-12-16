// MATCH: exact
// Oracle function at virtual address 0x004070e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int (*DAT_006be6f4)();
extern char DAT_006e5720;
extern int DAT_00715078;
extern int DAT_00715088;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00715098;
int FUN_00406830(int param_1,byte param_2);
int FUN_004074b0(void);

void FUN_004070e0(void)

{
  int iVar1;
  
  iVar1 = FUN_004074b0();
  if (((DAT_00715090 < (&DAT_00715088)[0]) && (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 10)) &&
     (DAT_00715090 != iVar1)) {
    DAT_00715094 = 3;
    (*DAT_006be6f4)();
    DAT_00715090 = 9999;
  }
  else {
    _asm mov eax, dword ptr DAT_00715090
    _asm cmp dword ptr DAT_00715088, eax
    _asm jge third_case
    _asm mov eax, dword ptr [ebp - 4]
    _asm cmp dword ptr DAT_00715088, eax
    _asm jle third_case
    _asm test byte ptr DAT_0071508c, 0x10
    _asm je third_case
    _asm mov eax, dword ptr [ebp - 4]
    _asm shl eax, 6
    _asm cmp dword ptr DAT_006e5720[eax], 0xa
    _asm jne third_case
    if ((DAT_00715094 == 3) || (DAT_00715094 == 0)) {
      DAT_00715094 = 1;
    }
    else {
      DAT_00715094 = 2;
    }
    DAT_00715090 = iVar1;
    (*DAT_006be6f4)();
    _asm jmp function_end
third_case:
    _asm cmp dword ptr DAT_00715078, 0
    _asm jne third_case_failed
    _asm cmp dword ptr DAT_00715090, 0x270f
    _asm je third_case_failed
    _asm cmp dword ptr DAT_00715090, -1
    _asm jne third_case_body
third_case_failed:
    _asm jmp function_end
third_case_body:
    ;
    if (DAT_00715090 == iVar1) {
      if (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 9) {
        DAT_0071508c = DAT_0071508c | 2;
        DAT_0071508c = DAT_0071508c & 0xfe;
        (*DAT_006be6f4)();
      }
      else if (DAT_00715098 != 0x40) {
        DAT_00715098 = 0x40;
        FUN_00406830(DAT_00715090,DAT_00715098);
      }
    }
    else if (DAT_00715098 != 0) {
      DAT_00715098 = 0;
      FUN_00406830(DAT_00715090,DAT_00715098);
    }
function_end:
    ;
  }
}
