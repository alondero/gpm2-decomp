// MATCH: exact
// Oracle function at virtual address 0x0052e2d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern unsigned char DAT_0064604f;
extern char DAT_00662c80;
extern unsigned char DAT_0066dc37;
int FUN_004a0a20(int param_1);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_0052e2d0(void)

{
  struct frame {
    int local_174;
    byte local_170;
    undefined1 local_16f [351];
    undefined1 *local_10;
    int local_c;
    undefined *local_8;
  } f;
  
  f.local_10 = f.local_16f;
  if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && (DAT_0066dc37 == '\x05')) {
    f.local_170 = '\0';
    _asm mov dword ptr [ebp - 0x170], 0
    _asm jmp first_scan_test
first_scan_increment:
    _asm inc dword ptr [ebp - 0x170]
first_scan_test:
    _asm cmp dword ptr [ebp - 0x170], 0x1a
    _asm jge first_scan_done
    {
      f.local_c = FUN_004a0a20(f.local_174);
      _asm mov eax, dword ptr [ebp - 8]
      _asm mov ecx, eax
      _asm shl eax, 9
      _asm add eax, ecx
      _asm add eax, ecx
      _asm lea eax, [eax + eax*2]
      _asm mov ecx, dword ptr DAT_00638ba8
      _asm movsx eax, word ptr [eax + ecx + 0xc]
      _asm cmp eax, dword ptr [ebp - 0x170]
      _asm jne first_scan_failed
      f.local_8 = &DAT_00662c80 +
                f.local_c * 0x438 +
                ((uint)*(byte *)(f.local_c * 0x606 + 0x21 + DAT_00638ba8) - 1) * 3 * 4;
      *f.local_10 = (undefined1)f.local_c;
      f.local_10 = f.local_10 + 1;
      *f.local_10 = *(undefined1 *)(f.local_c * 0x606 + 0x1a + DAT_00638ba8);
      f.local_10 = f.local_10 + 1;
      *f.local_10 = *(undefined1 *)(f.local_c * 0x606 + 0x21 + DAT_00638ba8);
      f.local_10 = f.local_10 + 1;
      if ((*(short *)(f.local_8 + 4) == *(short *)(f.local_8 + 6)) &&
         ((*(short *)(f.local_8 + 4) == 0 && (1 < *(byte *)(f.local_c * 0x606 + 0x21 + DAT_00638ba8)))))
      {
        *f.local_10 = 0x85;
        f.local_10 = f.local_10 + 1;
      }
      else {
        *f.local_10 = *(undefined1 *)(f.local_c * 0x606 + 6 + DAT_00638ba8);
        f.local_10 = f.local_10 + 1;
      }
      *f.local_10 = f.local_8[2];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = f.local_8[4];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = f.local_8[6];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = f.local_8[8];
      f.local_10 = f.local_10 + 1;
      _asm mov eax, dword ptr [ebp - 4]
      _asm movsx eax, word ptr [eax + 8]
      _asm mov ecx, dword ptr [ebp - 0xc]
      _asm mov byte ptr [ecx], ah
      _asm inc dword ptr [ebp - 0xc]
      _asm inc byte ptr [ebp - 0x16c]
      _asm jmp first_scan_continue
first_scan_failed:
      _asm jmp first_scan_done
first_scan_continue:
      _asm jmp first_scan_increment
    }
first_scan_done:
    ;
    _asm mov dword ptr [ebp - 0x170], 1
    _asm jmp second_scan_test
second_scan_increment:
    _asm inc dword ptr [ebp - 0x170]
second_scan_test:
    _asm mov eax, dword ptr [ebp - 0x170]
    _asm cmp dword ptr DAT_0057b2ea, eax
    _asm jle second_scan_done
    _asm xor eax, eax
    _asm mov al, byte ptr DAT_0064604f
    _asm mov edx, 1
    _asm mov cl, byte ptr [ebp - 0x170]
    _asm shl edx, cl
    _asm _emit 0x85
    _asm _emit 0xc2
    _asm je second_scan_continue
    FUN_00506c40(0x43,0,f.local_174,0,&f.local_170,(int)f.local_10 - (int)&f.local_170);
second_scan_continue:
    _asm jmp second_scan_increment
second_scan_done:
    ;
  }
}
