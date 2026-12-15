// MATCH: exact
// Oracle function at virtual address 0x00523930. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern short DAT_006811a0;
extern short DAT_006811aa;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006ac4d1;
extern unsigned char DAT_006b47aa;
int FUN_004a0a20(int param_1);

void FUN_00523930(int param_1)

{
  struct {
    int target;
    char *curve;
    uint gear;
    int speed;
  } frame;
  
  frame.curve = (char *)&DAT_006b4780 +
                (uint)*(byte *)(param_1 * 0x606 + 0x26 + DAT_00638ba8) * 0x90 +
                *(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0;
  frame.target = (int)*(short *)((int)&DAT_006811aa +
                                ((int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) >> 1) * 0xe);
  if (*(short *)(param_1 * 0x606 + 0x7a + DAT_00638ba8) == 1) {
    frame.target = frame.target - *(short *)(param_1 * 0x606 + 0x5a2 + DAT_00638ba8);
  }
  if (((DAT_0066dc37 == '\x05') && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) <= 1)) &&
     (*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) < DAT_006811a0 >> 1)) {
    *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
         *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) +
         *(short *)(FUN_004a0a20(0) * 0x606 + 0x53a + DAT_00638ba8) * 4;
    frame.target = (int)DAT_006811aa;
  }
  *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
       *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) +
       (int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8);
  if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
    switch (*(short *)(frame.curve + 0x2a)) {
    case 6:
      *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
           *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
           ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 2);
      break;
    case 5:
      *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
           *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
           ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 1);
      break;
    case 4:
      _asm xor eax, eax
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 9
      _asm add ecx, edx
      _asm add ecx, edx
      _asm lea ecx, [ecx + ecx*2]
      _asm mov edx, dword ptr DAT_00638ba8
      _asm movsx ecx, word ptr [ecx + edx + 0x53a]
      _asm sar ecx, 4
      _asm mov edx, dword ptr [ebp + 8]
      _asm mov ebx, edx
      _asm shl edx, 9
      _asm add edx, ebx
      _asm add edx, ebx
      _asm lea edx, [edx + edx*2]
      _asm mov ebx, dword ptr DAT_00638ba8
      _asm movsx edx, word ptr [edx + ebx + 0x53a]
      _asm sar edx, 1
      _asm add ecx, edx
      _asm sub eax, ecx
      _asm neg eax
      _asm mov ecx, dword ptr [ebp + 8]
      _asm mov edx, ecx
      _asm shl ecx, 9
      _asm add ecx, edx
      _asm add ecx, edx
      _asm lea ecx, [ecx + ecx*2]
      _asm mov edx, dword ptr DAT_00638ba8
      _asm sub dword ptr [ecx + edx + 0x536], eax
      if (DAT_006ac4d1 == 0) {
        *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
             *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
             ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 2);
      }
      break;
    }
  }
  if (14000 < *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) {
    if (*(byte *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) <
        *(byte *)(param_1 * 0x606 + 0x535 + DAT_00638ba8)) {
      (*(byte *)(param_1 * 0x606 + 0x534 + DAT_00638ba8))++;
      *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 8000;
      if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
        if (DAT_006ac4d1 == '\0') {
          if (*(short *)(frame.curve + 0x2a) == 5) {
            *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 2000;
          }
          else if (*(short *)(frame.curve + 0x2a) == 4) {
            *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 1000;
          }
        }
        else if (*(short *)(frame.curve + 0x2a) == 4) {
          *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 4000;
        }
      }
    }
    else if (16000 < *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) {
      *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 16000;
    }
  }
  frame.gear = (uint)*(byte *)(param_1 * 0x606 + 0x534 + DAT_00638ba8);
  frame.speed = *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8) +
            (uint)((*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
                   *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) *
                  *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) / 16000;
  if (frame.target < frame.speed) {
    if (*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8) < frame.target) {
      if (700 < frame.speed) {
        frame.speed = frame.speed + -700;
      }
      while ((frame.speed < *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) &&
             (0 < (int)frame.gear)) {
        frame.gear = frame.gear - 1;
      }
      *(undefined1 *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) = (undefined1)frame.gear;
      *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
           ((frame.speed - *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) * 16000) /
           (*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
           *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8));
    }
    else {
      while ((frame.target < *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) &&
             (0 < (int)frame.gear)) {
        frame.gear = frame.gear - 1;
      }
      *(undefined1 *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) = (undefined1)frame.gear;
      if (*(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) == 0) {
        *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 1;
      }
      else {
        *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
             ((frame.target - *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) * 16000) /
             (*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
             *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8));
      }
      if (*(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) < 1000) {
        *(undefined4 *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 1000;
      }
    }
  }
  frame.speed = *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8) +
            (uint)((*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
                   *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) *
                  *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) / 16000;
  *(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8) = (short)frame.speed;
}
