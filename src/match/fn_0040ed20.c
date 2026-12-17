// MATCH: exact
// Oracle function at virtual address 0x0040ed20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069c880;
extern unsigned char DAT_006b9558;
extern unsigned char DAT_006ba680;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006ba6f1;

void FUN_0040ed20(void)

{
  struct frame {
    uint local_40;
    uint local_3c;
    undefined1 auStack_38 [48];
    int local_8;
  } f;
  
  f.local_8 = 0;
  DAT_006b9558 = 0;
  DAT_006ba6f1 = 0;
  for (f.local_40 = 0; (int)f.local_40 < 10; f.local_40 = f.local_40 + 1) {
    if (*(ushort *)(&DAT_0069c880 + f.local_40 * 4) != 0xfa) {
      (&DAT_006ba680)[f.local_8 * 2] = (&DAT_0069c880)[f.local_40 * 4];
      (&DAT_006ba681)[f.local_8 * 2] = 1;
      f.local_8 = f.local_8 + 1;
      DAT_006ba6f1++;

    }
  }
  for (f.local_40 = 0; (int)f.local_40 < 0x30; f.local_40 = f.local_40 + 1) {
    f.local_3c = 0;
    _asm jmp scan_test
scan_increment:
    _asm inc dword ptr [ebp - 0x38]
scan_test:
    _asm xor eax, eax
    _asm mov al, byte ptr DAT_006ba6f1
    _asm cmp eax, dword ptr [ebp - 0x38]
    _asm jle scan_done
    _asm mov eax, dword ptr [ebp - 0x38]
    _asm mov al, byte ptr DAT_006ba680[eax*2]
    _asm and eax, 0xff
    _asm cmp eax, dword ptr [ebp - 0x3c]
    _asm jne scan_continue
    _asm jmp scan_done
scan_continue:
    _asm jmp scan_increment
scan_done:
    ;
    if (DAT_006ba6f1 == f.local_3c) {
      f.auStack_38[DAT_006b9558] = (undefined1)f.local_40;
      DAT_006b9558++;

    }
  }
  for (f.local_40 = 0; (int)f.local_40 < (int)(uint)DAT_006b9558; f.local_40 = f.local_40 + 1) {
    (&DAT_006ba680)[f.local_8 * 2] = f.auStack_38[f.local_40];
    (&DAT_006ba681)[f.local_8 * 2] = 0;
    f.local_8 = f.local_8 + 1;
  }
}
