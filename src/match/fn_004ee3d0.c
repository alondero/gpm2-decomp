// MATCH: exact
// Oracle function at virtual address 0x004ee3d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define fgets fgets_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef atoi
#undef fgets
#undef strlen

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

extern int DAT_005b03e8;
extern unsigned char DAT_005b0490;
extern int DAT_005b04a4;
extern int DAT_005b08d8;
extern unsigned char DAT_005b08e0;
extern unsigned char DAT_005b0a70;
extern unsigned char DAT_005b0a90;
int atoi();
int fgets();
int strlen();

void FUN_004ee3d0(void)

{
  struct frame {
    size_t sVar1;
    int local_6c;
    char local_68 [100];
  } f;
  
  f.local_6c = 0;
  fgets(f.local_68,0x62,DAT_005b03e8);
  _asm jmp parse_header
  _asm dec dword ptr DAT_005b08d8
  _asm jmp function_end
parse_header:
  DAT_005b08d8 = atoi(f.local_68);
  fgets(f.local_68,0x62,DAT_005b03e8);
  DAT_005b04a4 = atoi(f.local_68);
  _asm jmp loop_test
loop_increment:
  _asm inc dword ptr [ebp - 0x68]
loop_test:
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm cmp dword ptr DAT_005b04a4, eax
  _asm jle function_end
  {
    fgets(&DAT_005b08e0 + f.local_6c * 0x50,0x62,DAT_005b03e8);
    f.sVar1 = strlen(&DAT_005b08e0 + f.local_6c * 0x50);
    *(undefined1 *)(f.sVar1 + (int)&DAT_005b08e0 - 1 + f.local_6c * 0x50) = 0;
    fgets(f.local_68,0x62,DAT_005b03e8);
    *(int *)(&DAT_005b0490 + f.local_6c * 4) = atoi(f.local_68);
    fgets(f.local_68,0x62,DAT_005b03e8);
    *(int *)(&DAT_005b0a70 + f.local_6c * 4) = atoi(f.local_68);
    fgets(f.local_68,0x62,DAT_005b03e8);
    *(int *)(&DAT_005b0a90 + f.local_6c * 4) = atoi(f.local_68);
    _asm jmp loop_increment
  }
function_end:
  ;
}
