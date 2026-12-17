// MATCH: exact
// Oracle function at virtual address 0x005272f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memcpy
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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_0058abe0;
extern int DAT_00638ba8;
extern char DAT_00661140;
extern char DAT_0066d270;
extern int DAT_0066d3ac;
extern short DAT_0066d40a;
extern int DAT_00695f00;
int FUN_004f81f0(int param_1);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_00513da0(void);
int FUN_005274b0(void);
undefined4 FUN_00528050(void);
int memcpy();
int strcpy();
int strlen();

void FUN_005272f0(void)

{
  struct frame {
    int local_228;
    int local_224;
    byte local_220;
    char local_21f [523];
    size_t local_14;
    char *local_10;
    int local_c;
    int local_8;
  } f;
  
  f.local_8 = FUN_00528050();
  _asm cmp dword ptr [ebp - 4], 0
  _asm je guard_fail_first
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm jne guard_first_passed
guard_fail_first:
  _asm jmp function_end
guard_first_passed:
  _asm cmp dword ptr DAT_00695f00, offset FUN_00513da0
  _asm je guard_fail_second
  _asm cmp dword ptr DAT_0058abe0, offset FUN_00513da0
  _asm jne guard_body
guard_fail_second:
  _asm jmp function_end
guard_body:
  {
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
      f.local_c = 1;
      _asm jmp scan_test
scan_increment:
      _asm inc dword ptr [ebp - 8]
scan_test:
      _asm mov eax, dword ptr [ebp - 8]
      _asm cmp dword ptr DAT_0057b2ea, eax
      _asm jle scan_end
      {
        f.local_224 = 0;
        f.local_14 = 0xc;
        f.local_10 = f.local_21f;
        f.local_228 = 0;
        f.local_220 = (byte)f.local_8;
        for (f.local_224 = 0; f.local_224 < (int)(uint)f.local_220; f.local_224 = f.local_224 + 1) {
          if (*(short *)(*(int *)(&DAT_0066d270 + f.local_224 * 0xc) * 0x606 + 0x24 + DAT_00638ba8) ==
              f.local_c) {
            memcpy(f.local_10,&DAT_0066d270 + f.local_224 * 0xc,f.local_14);
            f.local_10 = f.local_10 + f.local_14;
            f.local_228 = f.local_228 + 1;
          }
        }
        strcpy(f.local_10,&DAT_00661140);
        f.local_10 = f.local_10 + strlen(&DAT_00661140) + 1;
        if (f.local_228 != 0) {
          FUN_00506c40(0x3c,0,0xfd,0,&f.local_220,(int)f.local_10 - (int)&f.local_220);
        }
        _asm jmp scan_increment
      }
scan_end:
      ;
    }
    FUN_004f81f0(0);
    DAT_0066d3ac = 0;
    FUN_005274b0();
  }
function_end:
  ;
}
