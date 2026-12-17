// MATCH: exact
// Oracle function at virtual address 0x004a7350. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006515b0;
extern unsigned char DAT_006515d6;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac4fe;
extern unsigned char DAT_006ac500;
extern unsigned char DAT_006ac502;
extern unsigned char DAT_006ac504;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad16e;
extern unsigned char DAT_006ad170;
extern unsigned char DAT_006ad172;
extern unsigned char DAT_006ad174;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d4e;
extern unsigned char DAT_006b3d50;
extern unsigned char DAT_006b3d52;
extern unsigned char DAT_006b3d54;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);

void FUN_004a7350(void)

{
  struct {
    int remaining;
    int current;
    int outer;
    int result;
    int values[6];
    int inner;
  } frame;

  frame.inner = 0;
  frame.outer = 0;
  frame.values[0] = 1;
  frame.values[1] = 0;
  frame.values[2] = 0;
  frame.values[3] = 0;
  frame.values[4] = 0;
  frame.values[5] = 0;
  for (; frame.outer < 3; frame.outer = frame.outer + 1) {
    switch (frame.outer) {
    case 0:
      frame.result = FUN_00441650(DAT_0069c994);
      frame.values[1] = (int)*(short *)(&DAT_006b3d54 + frame.result * 0x4c);
      frame.values[2] = (int)*(short *)(&DAT_006b3d52 + frame.result * 0x4c);
      frame.values[3] = (int)*(short *)(&DAT_006b3d50 + frame.result * 0x4c);
      frame.values[4] = (int)*(short *)(&DAT_006b3d4e + frame.result * 0x4c);
      frame.values[5] = (int)*(short *)(&DAT_006b3d4c + frame.result * 0x4c);
      break;
    case 1:
      frame.result = FUN_004416b0(DAT_0069c994);
      frame.values[1] = (int)*(short *)(&DAT_006ac504 + frame.result * 0x4c);
      frame.values[2] = (int)*(short *)(&DAT_006ac502 + frame.result * 0x4c);
      frame.values[3] = (int)*(short *)(&DAT_006ac500 + frame.result * 0x4c);
      frame.values[4] = (int)*(short *)(&DAT_006ac4fe + frame.result * 0x4c);
      frame.values[5] = (int)*(short *)(&DAT_006ac4fc + frame.result * 0x4c);
      break;
    case 2:
      frame.result = FUN_00441710(DAT_0069c994);
      frame.values[1] = (int)*(short *)(&DAT_006ad174 + frame.result * 0x4c);
      frame.values[2] = (int)*(short *)(&DAT_006ad172 + frame.result * 0x4c);
      frame.values[3] = (int)*(short *)(&DAT_006ad170 + frame.result * 0x4c);
      frame.values[4] = (int)*(short *)(&DAT_006ad16e + frame.result * 0x4c);
      frame.values[5] = (int)*(short *)(&DAT_006ad16c + frame.result * 0x4c);
      break;
    }
    frame.remaining = (int)*(short *)(&DAT_006515b0 + DAT_0069c994 * 0x62 + frame.outer * 2);
    for (frame.inner = 0; frame.inner < 6; frame.inner = frame.inner + 1) {
      frame.current = frame.values[frame.inner];
      if (frame.current > frame.remaining) {
        frame.current = frame.remaining;
      }
      frame.remaining = frame.remaining - -(-frame.current);
      _asm mov eax, dword ptr [ebp - 0x28]
      _asm mov ecx, dword ptr [ebp - 4]
      _asm mov edx, DAT_0069c994
      _asm mov ebx, edx
      _asm lea edx, [edx + edx*4]
      _asm lea edx, [ebx + edx*2]
      _asm lea edx, [edx + edx*8]
      _asm sub edx, ebx
      _asm lea ecx, [edx + ecx*2]
      _asm mov edx, dword ptr [ebp - 0x24]
      _asm lea edx, [edx + edx*2]
      _asm mov word ptr DAT_006515d6[ecx + edx*4], ax
    }
  }
}
