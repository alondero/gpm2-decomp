// MATCH: exact
// Oracle function at virtual address 0x004bedf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef rand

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006b47fa;
extern unsigned char DAT_006b488a;
extern unsigned char DAT_006b491a;
extern unsigned char DAT_00715f80;
int FUN_00430bb0(int param_1,int param_2);
undefined4 FUN_00464a80(int param_1,int param_2,int param_3);
int FUN_004c3bb0(uint param_1);
int FUN_004c9230(int param_1,int param_2);
int FUN_004c95b0(void);
byte * FUN_004c9950(int param_1,int param_2);
int FUN_004c99d0(void);
int FUN_004c9d00(undefined1 *param_1);
int memset();
int rand();

void FUN_004bedf0(void)

{
  struct {
    int random_rear;
    int random_front;
    int outer;
    int random_row;
    byte car;
    byte car_padding[3];
    byte *cursor;
    int position;
    int dead[9];
    byte input[16];
    int selector;
    int count;
    byte flags[16];
  } f;

  f.cursor = f.input;
  f.dead[0] = 3;
  f.dead[1] = 4;
  f.dead[2] = -1;
  f.dead[3] = -1;
  f.dead[4] = -1;
  f.dead[5] = -1;
  f.dead[6] = -1;
  f.dead[7] = -1;
  f.dead[8] = -1;
  memset(f.flags,0,0xd);
  f.count = FUN_004c9d00(f.cursor);
  for (f.outer = 0; f.outer <= f.count; f.outer = f.outer + 1) {
    f.car = *f.cursor;
    f.cursor = f.cursor + 1;
    FUN_004c9230(f.car,f.outer);
    *(ushort *)(&DAT_006b47fa + (uint)f.car * 0x1b0) = (ushort)DAT_006adb1e;
    *(ushort *)(&DAT_006b488a + (uint)f.car * 0x1b0) = (ushort)DAT_006adb1e;
    *(ushort *)(&DAT_006b491a + (uint)f.car * 0x1b0) = (ushort)DAT_006adb1e;
    FUN_00430bb0(f.car,0);
    FUN_00430bb0(f.car,1);
    FUN_00430bb0(f.car,2);
    for (f.selector = 0; f.selector < (int)(9 - (uint)(byte)(&DAT_0069f2a3)[(uint)f.car * 0xe78]);
        f.selector = f.selector + 1) {
      f.random_row = rand() * 0x13 / 0x7fff;
      f.position = (int)FUN_004c9950(f.car,f.random_row);
      if (f.position < (int)((byte)(&DAT_00715f80)[f.random_row] - 1)) {
        f.position = f.position + 1;
        _asm mov al, byte ptr [ebp - 0x50]
        _asm xor ecx, ecx
        _asm mov cl, byte ptr [ebp - 0x58]
        _asm mov edx, ecx
        _asm lea ecx, [ecx + ecx*8]
        _asm lea ecx, [edx + ecx*4]
        _asm lea ecx, [ecx + ecx*4]
        _asm lea ecx, [ecx + ecx*4]
        _asm add ecx, edx
        _asm mov edx, dword ptr [ebp - 0x5c]
        _asm shl edx, 4
        _asm lea ecx, [edx + ecx*4]
        _asm mov edx, dword ptr [ebp - 0x50]
        _asm mov byte ptr DAT_0069f16c[ecx + edx], al
      }
    }
    for (f.selector = 0; f.selector < 0x4e; f.selector = f.selector + 1) {
      if ((((&DAT_006adb21)[f.selector * 0xae] == f.car) &&
          ((byte)(&DAT_006adb22)[f.selector * 0xae] < 2)) &&
         (0x27 < (byte)(&DAT_006adb2a)[f.selector * 0xae])) {
        _asm mov eax, dword ptr [ebp - 0x18]
        _asm mov ecx, eax
        _asm shl eax, 3
        _asm sub eax, ecx
        _asm lea eax, [eax + eax*4]
        _asm lea eax, [eax + eax*4]
        _asm sub eax, ecx
        _asm mov al, byte ptr DAT_006adb22[eax]
        _asm and eax, 0xff
        _asm inc eax
        _asm xor ecx, ecx
        _asm mov cl, byte ptr [ebp - 0x58]
        _asm or al, byte ptr [ebp + ecx - 0x10]
        _asm xor ecx, ecx
        _asm mov cl, byte ptr [ebp - 0x58]
        _asm mov byte ptr [ebp + ecx - 0x10], al
      }
    }
  }
  FUN_004c95b0();
  FUN_004c99d0();
  f.selector = FUN_004c3bb0(0xc);
  if ((&DAT_0069eb3b)[f.selector * 0xe78] == '\0') {
    f.random_front = rand() * 0xd / 0x7fff;
    f.random_rear = rand() * 0x1c / 0x7fff;
    if (0 < ((int)(byte)(&DAT_0069eb50)[f.random_front * 0xe78] + 1) * rand() / 0x7fff) {
      FUN_00464a80(f.random_front,f.selector,f.random_rear);
    }
  }
}
