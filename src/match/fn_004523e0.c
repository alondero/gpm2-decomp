// MATCH: exact
// Oracle function at virtual address 0x004523e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_0069df04;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb39;
extern unsigned char DAT_0069eb3a;
extern unsigned char DAT_0069eb58;
extern unsigned char DAT_0069f2a2;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006adb89;
int FUN_0042ae40(int param_1, int param_2);
uint FUN_0042ae80(int param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_00452350(uint param_1);

undefined4 FUN_004523e0(int param_1,uint param_2)

{
  struct {
    int flag;
    int category;
    int loop;
    int temp;
  } frame;

  frame.category = FUN_00452350(param_2);
  if (frame.category > 4) {
    return 1;
  }
  if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
     (4 < (byte)(&DAT_0069f2a8)[param_1 * 0xe78])) {
    return 2;
  }
  if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
     (*(int *)(&DAT_0069def6 + param_2 * 0x20) == 0) &&
     ((byte)(&DAT_0069f2a8)[param_1 * 0xe78] < 8)) {
    frame.flag = 0;
    if ((int)(byte)(&DAT_0069eb58)[param_1 * 0xe78] ==
        *(short *)(&DAT_0069defe + param_2 * 0x20)) {
      frame.flag = 1;
    }
    else {
      for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
        frame.temp = FUN_004417d0(param_1,frame.loop) - 1;
        if ((frame.temp >= 0) &&
           ((int)(byte)(&DAT_006adb89)[frame.temp * 0xae] ==
            *(short *)(&DAT_0069defe + param_2 * 0x20))) {
          frame.flag = 1;
        }
        if (FUN_0042ae40(param_1,frame.loop) != 0) {
          frame.temp = FUN_0042ae80(param_1,frame.loop);
          if ((int)(byte)(&DAT_006adb89)[frame.temp * 0xae] ==
              *(short *)(&DAT_0069defe + param_2 * 0x20)) {
            frame.flag = 1;
          }
        }
      }
    }
    if (frame.flag == 0) {
      return 3;
    }
  }
  if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
     (3 < (byte)(&DAT_0069eb37)[param_1 * 0xe78]) &&
     ((byte)(&DAT_0069eb37)[param_1 * 0xe78] != 0xff)) {
    return 4;
  }
    _asm mov eax, dword ptr [ebp + 0xc]
    _asm shl eax, 5
    _asm movsx eax, word ptr DAT_0069df04[eax]
    _asm cmp eax, 1
    _asm jne class5_done
    _asm mov eax, dword ptr [ebp + 0xc]
    _asm shl eax, 5
    _asm cmp dword ptr DAT_0069def6[eax], 0
    _asm jne class5_done
    _asm mov eax, dword ptr [ebp + 8]
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*8]
    _asm lea eax, [ecx + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm add eax, ecx
    _asm mov al, byte ptr DAT_0069eb58[eax*4]
    _asm and eax, 0xff
    _asm mov ecx, dword ptr [ebp + 0xc]
    _asm shl ecx, 5
    _asm movsx ecx, word ptr DAT_0069defe[ecx]
    _asm cmp eax, ecx
    _asm je class5_false
    _asm push 0
    _asm mov eax, dword ptr [ebp + 8]
    _asm push eax
    _asm call FUN_004417d0
    _asm add esp, 8
    _asm dec eax
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm sub eax, ecx
    _asm mov al, byte ptr DAT_006adb89[eax]
    _asm and eax, 0xff
    _asm mov ecx, dword ptr [ebp + 0xc]
    _asm shl ecx, 5
    _asm movsx ecx, word ptr DAT_0069defe[ecx]
    _asm cmp eax, ecx
    _asm je class5_false
    _asm push 1
    _asm mov eax, dword ptr [ebp + 8]
    _asm push eax
    _asm call FUN_004417d0
    _asm add esp, 8
    _asm dec eax
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm sub eax, ecx
    _asm mov al, byte ptr DAT_006adb89[eax]
    _asm and eax, 0xff
    _asm mov ecx, dword ptr [ebp + 0xc]
    _asm shl ecx, 5
    _asm movsx ecx, word ptr DAT_0069defe[ecx]
    _asm cmp eax, ecx
    _asm jne class5_final
class5_false:
    _asm jmp class5_done
class5_final:
    _asm push 2
    _asm mov eax, dword ptr [ebp + 8]
    _asm push eax
    _asm call FUN_004417d0
    _asm add esp, 8
    _asm test eax, eax
    _asm je class5_return
    _asm push 2
    _asm mov eax, dword ptr [ebp + 8]
    _asm push eax
    _asm call FUN_004417d0
    _asm add esp, 8
    _asm dec eax
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm sub eax, ecx
    _asm mov al, byte ptr DAT_006adb89[eax]
    _asm and eax, 0xff
    _asm mov ecx, dword ptr [ebp + 8]
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm add ecx, edx
    _asm mov cl, byte ptr DAT_0069eb58[ecx*4]
    _asm and ecx, 0xff
    _asm cmp eax, ecx
    _asm jne class5_return
    _asm jmp class5_done
class5_return:
  return 5;
class5_done:
  ;
  if ((frame.category >= 2) &&
     (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1)) {
    return 6;
  }
  if (((byte)(&DAT_0069eb35)[param_1 * 0xe78] != param_2) &&
     (frame.category >= 1) &&
     (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 0)) {
    return 7;
  }
  if ((uint)(*(int *)(&DAT_0069def6 + param_2 * 0x20) * 3) >=
      *(uint *)(&DAT_0069f4ec + param_1 * 0xe78)) {
    return 8;
  }
  if ((byte)(&DAT_0069eb35)[param_1 * 0xe78] != param_2) {
    if ((byte)(&DAT_0069eb39)[param_1 * 0xe78] == param_2) {
      return 9;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
       ((byte)(&DAT_0069eb3a)[param_1 * 0xe78] == param_2)) {
      return 10;
    }
  }
  if (3 < (byte)(&DAT_0069f2a2)[param_1 * 0xe78]) {
    return 0xb;
  }
  if (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) {
    return -1;
  }
  if (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1) {
    return -2;
  }
  else {
    return -3;
  }
}
