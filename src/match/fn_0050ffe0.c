// MATCH: exact
// Oracle function at virtual address 0x0050ffe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_00651254;
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
extern unsigned char DAT_0069cbb0;
int FUN_00522ca0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);

void FUN_0050ffe0(void)

{
  struct frame {
    int bflag;
    int current;
    int inner;
    int outer;
    int score_temp;
    int count;
    int indexes[39];
    int scores[39];
    int best_temp;
    int unused[3];
    int points[39];
  } f;
  
  f.count = 0;
  for (f.outer = 0; f.outer < 0x27; f.outer = f.outer + 1) {
    f.indexes[f.outer] = f.outer;
    if ((*(unsigned char *)(f.outer * 0x606 + 0x514 + DAT_00638ba8) == '\x05') ||
       (*(unsigned char *)(f.outer * 0x606 + 0x514 + DAT_00638ba8) == '\x19')) {
      f.bflag = true;
    }
    else {
      f.bflag = false;
    }
    if (!f.bflag) {
      f.scores[f.outer] = -3;
      f.points[f.outer] = -3;
    }
    else {
      f.count = f.count + 1;
      f.scores[f.outer] =
           (0 + (*(short *)(&DAT_0065125a + f.outer * 0xe) * 1)) * 100 +
           (0 + (*(short *)(&DAT_00651256 + f.outer * 0xe) * 1)) * 360000 +
           (int)(*(short *)(&DAT_0065125c + f.outer * 0xe) * 1) / 100 +
           *(short *)(&DAT_00651258 + f.outer * 0xe) * 6000;
      f.scores[f.outer] =
           f.scores[f.outer] + *(short *)(f.outer * 0x606 + 0xc + DAT_00638ba8) * 20000;
      f.points[f.outer] = (int)*(short *)(&DAT_00651254 + f.outer * 0xe);
    }
  }
  _asm mov dword ptr [ebp - 0x1f0], 0
  _asm jmp outer_increment_test
outer_increment:
  _asm inc dword ptr [ebp - 0x1f0]
outer_increment_test:
  _asm cmp dword ptr [ebp - 0x1f0], 0x26
  _asm jge outer_done
  _asm mov dword ptr [ebp - 0x1f4], 0
  _asm jmp inner_increment_test
inner_increment:
  _asm inc dword ptr [ebp - 0x1f4]
inner_increment_test:
  _asm cmp dword ptr [ebp - 0x1f4], 0x26
  _asm jge inner_done
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x9c]
  _asm cmp dword ptr [ebp + eax*4 - 0x98], ecx
  _asm jle tied_score_test
    f.score_temp = f.scores[f.inner + 1];
    f.scores[f.inner + 1] = f.scores[f.inner];
    f.scores[f.inner] = f.score_temp;
    f.best_temp = f.points[f.inner + 1];
    f.points[f.inner + 1] = f.points[f.inner];
    f.points[f.inner] = f.best_temp;
    f.best_temp = f.indexes[f.inner + 1];
    f.indexes[f.inner + 1] = f.indexes[f.inner];
    f.indexes[f.inner] = f.best_temp;
  _asm jmp inner_increment
tied_score_test:
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x9c]
  _asm cmp dword ptr [ebp + eax*4 - 0x98], ecx
  _asm jne empty_else
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp - 0x1f4]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x144]
  _asm cmp dword ptr [ebp + eax*4 - 0x148], ecx
  _asm jle empty_else
    f.score_temp = f.scores[f.inner + 1];
    f.scores[f.inner + 1] = f.scores[f.inner];
    f.scores[f.inner] = f.score_temp;
    f.best_temp = f.points[f.inner + 1];
    f.points[f.inner + 1] = f.points[f.inner];
    f.points[f.inner] = f.best_temp;
    f.best_temp = f.indexes[f.inner + 1];
    f.indexes[f.inner + 1] = f.indexes[f.inner];
    f.indexes[f.inner] = f.best_temp;
  _asm jmp inner_increment
empty_else:
  _asm jmp inner_increment
inner_done:
  _asm jmp outer_increment
outer_done:
  ;
  f.best_temp = f.indexes[0];
  *(undefined2 *)(f.best_temp * 0x606 + 0x4ea + DAT_00638ba8) = 2;
  *(undefined2 *)(f.best_temp * 0x606 + 0x4ec + DAT_00638ba8) = 0;
  *(undefined2 *)(f.best_temp * 0x606 + 0x4ee + DAT_00638ba8) = 0;
  *(undefined2 *)(f.best_temp * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
  for (f.outer = 0; f.outer < f.count; f.outer = f.outer + 1) {
    f.current = f.indexes[f.outer];
    if ((f.outer != 0) &&
       (*(unsigned char *)(f.current * 0x606 + 0x21 + DAT_00638ba8) ==
        *(unsigned char *)(f.best_temp * 0x606 + 0x21 + DAT_00638ba8))) {
      *(undefined2 *)(f.current * 0x606 + 0x4ea + DAT_00638ba8) = 2;
      *(undefined2 *)(f.current * 0x606 + 0x4ec + DAT_00638ba8) = 0;
      *(undefined2 *)(f.current * 0x606 + 0x4ee + DAT_00638ba8) = 0;
      *(undefined2 *)(f.current * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
    }
    FUN_00522ca0(&DAT_0069cbb0,f.current,(int)*(short *)(f.current * 0x606 + 0x4ea + DAT_00638ba8),
                 (int)*(short *)(f.current * 0x606 + 0x4ec + DAT_00638ba8),
                 (int)*(short *)(f.current * 0x606 + 0x4ee + DAT_00638ba8),
                 (int)*(short *)(f.current * 0x606 + 0x4f0 + DAT_00638ba8),
                 *(undefined1 *)(f.current * 0x606 + 0x21 + DAT_00638ba8));
  }
}
