// MATCH: exact
// Oracle function at virtual address 0x00419450. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define rand rand_hidden
#include <windows.h>
#undef memcpy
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
extern unsigned char DAT_0069f339;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb5a;
extern unsigned char DAT_006adb7f;
extern unsigned char DAT_006adb8b;
int FUN_00427580(int param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);
int memcpy();
int rand();

void FUN_00419450(undefined1 param_1,int param_2,undefined1 param_3)

{
  struct {
    int temp0;
    int temp1;
    int loop;
    int target;
    int bestindex;
    int value;
  } frame;

  frame.loop = 0;
  do {
    frame.target = (rand() * 0x1e) / 0x7fff + 0x1e;
  } while ((byte)(&DAT_006adb21)[frame.target * 0xae] <= 0xd);
  if (0x4e <= param_2) {
high_scan_loop:
    param_2 = param_2 + -1;
    _asm js high_scan_done
    _asm mov eax, dword ptr [ebp + 0xc]
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm sub eax, ecx
    _asm mov al, byte ptr DAT_006adb21[eax]
    _asm and eax, 0xff
    _asm cmp eax, 0xe
    _asm je high_scan_done
    _asm jmp high_scan_loop
high_scan_done:
    ;
  }
  else {
    _asm mov eax, dword ptr [ebp + 0xc]
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm sub eax, ecx
    _asm mov al, byte ptr DAT_006adb21[eax]
    _asm and eax, 0xff
    _asm cmp eax, 0xe
    _asm jne low_candidate
    _asm jmp low_done
low_candidate:
    _asm cmp dword ptr [ebp + 0xc], 0x4e
    _asm je low_done
    {
      frame.value = 0x7fff;
      for (frame.loop = 0; frame.loop < 0xd; frame.loop = frame.loop + 1) {
        if (((byte)(&DAT_0069eb3b)[frame.loop * 0xe78] == 0) &&
           (*(ushort *)(&DAT_006adb5a + (FUN_004417d0(frame.loop,0) + -1) * 0xae) <
            (ushort)frame.value)) {
          frame.value = *(ushort *)(&DAT_006adb5a + (FUN_004417d0(frame.loop,0) + -1) * 0xae);
          frame.bestindex = frame.loop;
        }
      }
      frame.temp1 = FUN_004417d0(frame.bestindex,1);
      (&DAT_006adb22)[(frame.temp1 + -1) * 0xae] = 2;
      frame.temp0 = FUN_004417d0(frame.bestindex,0);
      (&DAT_006adb22)[(frame.temp0 + -1) * 0xae] = 1;
      frame.value = FUN_004417d0(frame.bestindex,2) + -1;
      if (0 <= frame.value) {
        memcpy(&DAT_006adb20 + frame.value * 0xae,&DAT_006adb20 + param_2 * 0xae,0xae);
        (&DAT_006adb21)[frame.value * 0xae] = (undefined1)frame.bestindex;
        (&DAT_006adb22)[frame.value * 0xae] = 0;
      }
    }
low_done:
    ;
  }
  FUN_00427580(frame.target + 0x1e,param_2);
  if ((&DAT_006adb21)[param_2 * 0xae] != '\x0e') {
    (&DAT_006adb21)[param_2 * 0xae] = param_1;
    (&DAT_006adb22)[param_2 * 0xae] = param_3;
  }
  (&DAT_006adb8b)[param_2 * 0xae] = 0;
  (&DAT_006adb7f)[param_2 * 0xae] = 0xff;
  (&DAT_0069f339)[(uint)(byte)(&DAT_006adb21)[param_2 * 0xae] * 0xe78 + param_2] = 0;
}
