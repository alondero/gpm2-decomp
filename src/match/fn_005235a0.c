// MATCH: exact
// Oracle function at virtual address 0x005235a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47fc;
extern unsigned char DAT_006b4800;
extern unsigned char DAT_006b4802;

void FUN_005235a0(void)

{
  struct frame {
    int local_34;
    int sVar1;
    int local_2c;
    int local_28;
    int iVar2;
    int local_20 [7];
  } f;
  
  f.local_28 = 0;
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je guard_body
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je guard_body
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm jne guard_body
  _asm jmp function_end
guard_body:
    for (; f.local_28 < 0x27; f.local_28 = f.local_28 + 1) {
      f.iVar2 = (uint)*(byte *)(f.local_28 * 0x606 + 0x26 + DAT_00638ba8) * 0x90 +
              *(short *)(f.local_28 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0 + (int)&DAT_006b4780;
      *(undefined2 *)(f.local_28 * 0x606 + 0x5a2 + DAT_00638ba8) =
           *(undefined2 *)(f.iVar2 + 0x7c);
      *(undefined2 *)(f.local_28 * 0x606 + 0x5a4 + DAT_00638ba8) =
           *(undefined2 *)(f.iVar2 + 0x7c);
      *(undefined2 *)(f.local_28 * 0x606 + 0x53a + DAT_00638ba8) =
           *(undefined2 *)(f.iVar2 + 0x80);
      *(char *)(f.local_28 * 0x606 + 0x535 + DAT_00638ba8) = *(unsigned char *)(f.iVar2 + 0x2a) + -1;
      f.local_34 = (uint)*(byte *)(f.local_28 * 0x606 + 0x535 + DAT_00638ba8);
      if (6 < f.local_34) {
        f.local_34 = 4;
      }
      *(undefined2 *)(f.local_28 * 0x606 + 0x530 + DAT_00638ba8) = 0;
      *(undefined1 *)(f.local_28 * 0x606 + 0x534 + DAT_00638ba8) = 0;
      *(undefined4 *)(f.local_28 * 0x606 + 0x536 + DAT_00638ba8) = 0;
      f.local_20[0] = 0;
      for (f.local_2c = 1; f.local_2c <= (int)f.local_34; f.local_2c = f.local_2c + 1) {
        f.local_20[f.local_2c] = (int)*(short *)(f.iVar2 + f.local_2c * 2 + 0x1c);
      }
      f.sVar1 = *(short *)(f.iVar2 + 0x82) - 7000;
      for (f.local_2c = 1; f.local_2c <= (int)f.local_34; f.local_2c = f.local_2c + 1) {
        *(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x540 + DAT_00638ba8) =
             (f.local_20[f.local_2c] * f.sVar1) / f.local_20[f.local_34] + 7000;
        if (*(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x540 + DAT_00638ba8) < 2000) {
          *(undefined4 *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x53c + DAT_00638ba8) = 100;
        }
        else {
          *(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x53c + DAT_00638ba8) =
               *(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x540 + DAT_00638ba8) + -2000;
        }
      }
      *(int *)(f.local_28 * 0x606 + f.local_34 * 8 + 0x540 + DAT_00638ba8) =
           (int)*(short *)(f.iVar2 + 0x82);
      *(undefined4 *)(f.local_28 * 0x606 + 0x540 + DAT_00638ba8) = 7000;
      *(undefined4 *)(f.local_28 * 0x606 + 0x53c + DAT_00638ba8) = 0;
    }
function_end:
  ;
}
