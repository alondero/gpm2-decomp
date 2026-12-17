// MATCH: exact
// Oracle function at virtual address 0x004d1de0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb66;
extern unsigned char DAT_0069eb68;
extern unsigned char DAT_0069eb6a;
extern unsigned char DAT_0069eb6c;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006adb1e;
extern char DAT_006b47fa[];
extern unsigned char DAT_006b4808[];
extern short DAT_00716120;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_004d1de0(undefined4 param_1,int param_2)

{
  struct {
    int loop[1];
    uint packet[21];
    uint *out;
  } frame;
  
  frame.out = frame.packet;
  *frame.out = param_2;
  frame.out = frame.out + 1;
  *frame.out = (int)DAT_00716120;
  frame.out = frame.out + 1;
  *frame.out = (uint)DAT_006adb1e;
  frame.out = frame.out + 1;
  *frame.out = (uint)(byte)(&DAT_0069eb35)[param_2 * 0xe78];
  frame.out = frame.out + 1;
  *frame.out = *(uint *)(&DAT_0069f4ec + param_2 * 0xe78);
  frame.out = frame.out + 1;
  *frame.out = (uint)(byte)(&DAT_0069eb6c)[param_2 * 0xe78];
  frame.out = frame.out + 1;
  *frame.out = (uint)*(ushort *)(&DAT_0069eb6a + param_2 * 0xe78);
  frame.out = frame.out + 1;
  *frame.out = (uint)*(ushort *)(&DAT_0069eb68 + param_2 * 0xe78);
  frame.out = frame.out + 1;
  *frame.out = (uint)*(ushort *)(&DAT_0069eb66 + param_2 * 0xe78);
  frame.out = frame.out + 1;
  for (frame.loop[0] = 0; frame.loop[0] < 3; frame.loop[0] = frame.loop[0] + 1) {
    _asm mov eax, dword ptr [ebp + 0xc]
    _asm lea eax, [eax + eax*2]
    _asm lea eax, [eax + eax*8]
    _asm shl eax, 4
    _asm mov ecx, dword ptr [ebp - 0x5c]
    _asm lea ecx, [ecx + ecx*8]
    _asm shl ecx, 4
    _asm mov al, byte ptr DAT_006b4808[eax + ecx]
    _asm and eax, 0xff
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov dword ptr [ecx], eax
    frame.out = frame.out + 1;
    _asm mov eax, dword ptr [ebp + 0xc]
    _asm lea eax, [eax + eax*2]
    _asm lea eax, [eax + eax*8]
    _asm shl eax, 4
    _asm mov ecx, dword ptr [ebp - 0x5c]
    _asm lea ecx, [ecx + ecx*8]
    _asm shl ecx, 4
    _asm movsx eax, word ptr DAT_006b47fa[eax + ecx]
    _asm mov ecx, dword ptr [ebp - 4]
    _asm mov dword ptr [ecx], eax
    frame.out = frame.out + 1;
  }
  FUN_00506c40(0x56,0,param_1,0,frame.packet,0x54);
}
