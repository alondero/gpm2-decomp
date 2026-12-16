// MATCH: partial (masked 99.9%, 0 differ)
// Oracle function at virtual address 0x0044c1a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memset
#undef strchr
#undef strcpy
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
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0057b2ea;
extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_00509ad0(LPARAM param_1);
int memset();
int strchr();
int strcpy();
int strlen();

void FUN_0044c1a0(void)

{
  int iVar1;

  struct frame {
    int local_2c8;
    char local_2c4 [500];
    int local_d0;
    char local_cc [200];
  } f;
  
  f.local_2c4[0] = '\0';
  f.local_d0 = 0;
  LoadStringA(DAT_006f7348,0x3b93,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_00509ad0(iVar1);
  f.local_2c8 = 0;
  _asm jmp scan_test
scan_increment:
  _asm inc dword ptr [ebp - 0x2c4]
scan_test:
  _asm mov eax, dword ptr [ebp - 0x2c4]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle scan_end
  {
    FUN_00509ad0(f.local_cc);
    strcpy(strchr(f.local_2c4,0) + 1,f.local_cc);
    f.local_d0 = strlen(f.local_cc) + 1;
    _asm jmp scan_increment
  }
scan_end:
  memset(f.local_cc,0x2d,0xc6);
  FUN_00509ad0(f.local_cc);
  FUN_00506c40(0x67,0,0xfe,0,f.local_2c4,f.local_d0);
}
