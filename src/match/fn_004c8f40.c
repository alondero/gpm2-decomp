// MATCH: exact
// Oracle function at virtual address 0x004c8f40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61e;
extern char DAT_0069f61f;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb80;

void FUN_004c8f40(void)

{
  struct {
    uint local_28;
    int unused_20;
    int local_20;
    int local_1c;
    int local_18;
    int local_14;
    int local_10;
    int local_c;
    uint local_8;
  } s;
  
  s.local_18 = -1;
  s.local_14 = -1;
  s.local_c = -1;
  for (s.local_28 = 0; (int)s.local_28 < 0x4e; s.local_28 = s.local_28 + 1) {
    if (((&DAT_006adb80)[s.local_28 * 0xae] == '\0') && ((&DAT_006adb21)[s.local_28 * 0xae] != '\x0e'))
    {
      s.local_c = s.local_28;
    }
  }
  s.local_8 = 0xffffffff;
  if (s.local_c == -1) {
    for (s.local_28 = 0; (int)s.local_28 < 0xd; s.local_28 = s.local_28 + 1) {
      if ((*(short *)(&DAT_0069f3e2 + (DAT_006adb1e - 1) * 0x1c + s.local_28 * 0xe78) == 0) &&
         ((&DAT_0069eb3b)[s.local_28 * 0xe78] != '\x02')) {
        s.local_8 = s.local_28;
        break;
      }
    }
  }
  else {
    s.local_8 = (uint)(byte)(&DAT_006adb21)[s.local_c * 0xae];
  }
  if (s.local_8 == 0xffffffff) {
  }
  else {
    for (s.local_28 = 0; (int)s.local_28 < 0xd; s.local_28 = s.local_28 + 1) {
      for (s.local_10 = 0; s.local_10 < 3; s.local_10 = s.local_10 + 1) {
        if ((&DAT_0069f61e)[s.local_28 * 0xe78 + s.local_10] == '\x01') {
          s.local_18 = s.local_28;
          s.local_20 = s.local_10;
        }
        else if ((&DAT_0069f61e)[s.local_28 * 0xe78 + s.local_10] == '\x02') {
          s.local_14 = s.local_28;
          s.local_1c = s.local_10;
        }
      }
    }
    s.local_8 = (uint)(byte)(&DAT_006adb21)[s.local_c * 0xae];
    if (s.local_18 != -1) {
      _asm mov eax, dword ptr [ebp - 0x1c]
      _asm mov ecx, dword ptr [ebp - 4]
      _asm mov edx, ecx
      _asm lea ecx, [ecx + ecx*8]
      _asm lea ecx, [edx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm add ecx, edx
      _asm mov al, byte ptr DAT_0069f61e[eax + ecx*4]
      _asm mov ecx, dword ptr [ebp - 0x14]
      _asm mov edx, ecx
      _asm lea ecx, [ecx + ecx*8]
      _asm lea ecx, [edx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm add ecx, edx
      _asm mov edx, dword ptr [ebp - 0x1c]
      _asm mov byte ptr DAT_0069f61e[edx + ecx*4], al
    }
    if (s.local_14 != -1) {
      _asm mov eax, dword ptr [ebp - 0x18]
      _asm mov ecx, dword ptr [ebp - 4]
      _asm mov edx, ecx
      _asm lea ecx, [ecx + ecx*8]
      _asm lea ecx, [edx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm add ecx, edx
      _asm mov al, byte ptr DAT_0069f61e[eax + ecx*4]
      _asm mov ecx, dword ptr [ebp - 0x10]
      _asm mov edx, ecx
      _asm lea ecx, [ecx + ecx*8]
      _asm lea ecx, [edx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm add ecx, edx
      _asm mov edx, dword ptr [ebp - 0x18]
      _asm mov byte ptr DAT_0069f61e[edx + ecx*4], al
    }
    (&DAT_0069f61e)[s.local_8 * 0xe78] = 1;
    (&DAT_0069f61f)[s.local_8 * 0xe78] = 2;
  }
}
