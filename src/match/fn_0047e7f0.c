// MATCH: exact
// Oracle function at virtual address 0x0047e7f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006b2e40;
extern unsigned int DAT_006b742c;
extern unsigned int DAT_006b7430;

void FUN_0047e7f0(void)

{
  struct {
    int local_18;
    int local_14;
    int local_10;
    undefined4 uVar1;
    int local_8;
  } s;
  
  s.local_8 = 0x19;
  for (s.local_10 = 0; s.local_10 < 0x1a; s.local_10 = s.local_10 + 1) {
    (&DAT_006b7430)[s.local_10] = s.local_10;
  }
  for (s.local_14 = 4; s.local_14 >= 0; s.local_14 = s.local_14 + -1) {
    for (s.local_10 = 0x19; s.local_10 >= 0; s.local_10 = s.local_10 + -1) {
      if (*(short *)(&DAT_006b2e40 + (&DAT_006b7430)[s.local_10] * 0x1a) == s.local_14) {
        s.uVar1 = (&DAT_006b7430)[s.local_10];
        _asm mov eax, dword ptr [ebp - 0xc]
        _asm inc eax
        _asm mov dword ptr [ebp - 0x14], eax
        _asm jmp copy_test
copy_increment:
        _asm inc dword ptr [ebp - 0x14]
copy_test:
        _asm mov eax, dword ptr [ebp - 4]
        _asm cmp dword ptr [ebp - 0x14], eax
        _asm jg copy_done
        (&DAT_006b742c)[s.local_18] = (&DAT_006b7430)[s.local_18];
        _asm jmp copy_increment
copy_done:
        ;
        (&DAT_006b7430)[s.local_8] = s.uVar1;
        s.local_8 = s.local_8 + -1;
      }
    }
  }
}
