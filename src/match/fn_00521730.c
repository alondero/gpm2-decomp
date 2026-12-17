// MATCH: exact
// Oracle function at virtual address 0x00521730. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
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

extern int DAT_00638ba8;
extern char DAT_00647460;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern short DAT_0066d252;
extern short DAT_0066d26a;
int rand();

void FUN_00521730(void)

{
  struct {
    int inner;
    int final_loop;
    int row;
    int temp_time;
    int indices[39];
    int valid_count;
    int times[39];
    int temp_swap;
    int pass;
    int scores[39];
  } f;

  f.valid_count = 0;
  f.pass = 0;
  for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
    f.indices[f.row] = f.row;
    _asm mov eax, dword ptr [ebp - 0x1e8]
    _asm mov ecx, eax
    _asm shl eax, 9
    _asm add eax, ecx
    _asm add eax, ecx
    _asm lea eax, [eax + eax*2]
    _asm mov ecx, dword ptr DAT_00638ba8
    _asm mov al, byte ptr [eax + ecx + 0x514]
    _asm and eax, 0xff
    _asm cmp eax, 8
    _asm jl row_valid
    f.times[f.row] = -3;
    f.scores[f.row] = -3;
    _asm jmp row_valid_done
row_valid:
    f.valid_count = f.valid_count + 1;
    _asm mov eax, dword ptr [ebp - 0x1e8]
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm movsx ecx, word ptr DAT_00651258[eax*2]
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*2]
    _asm lea ecx, [ecx + ecx*4]
    _asm shl ecx, 4
    _asm mov eax, dword ptr [ebp - 0x1e8]
    _asm mov edx, eax
    _asm shl eax, 3
    _asm sub eax, edx
    _asm movsx eax, word ptr DAT_0065125a[eax*2]
    _asm shl eax, 2
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm add ecx, eax
    _asm mov eax, dword ptr [ebp - 0x1e8]
    _asm mov edx, eax
    _asm shl eax, 3
    _asm sub eax, edx
    _asm movsx eax, word ptr DAT_00651256[eax*2]
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*2]
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*2]
    _asm lea eax, [eax + eax*4]
    _asm shl eax, 6
    _asm add ecx, eax
    _asm mov eax, dword ptr [ebp - 0x1e8]
    _asm mov edx, eax
    _asm shl eax, 3
    _asm sub eax, edx
    _asm mov ebx, 0x64
    _asm movsx eax, word ptr DAT_0065125c[eax*2]
    _asm cdq
    _asm idiv ebx
    _asm add ecx, eax
    _asm mov eax, dword ptr [ebp - 0x1e8]
    _asm mov dword ptr [ebp + eax*4 - 0x140], ecx
    f.scores[f.row] = (int)*(short *)(&DAT_00651254 + f.row * 0xe);
    if ((*(short *)(f.row * 0x606 + 6 + DAT_00638ba8) == 0x82) &&
       (DAT_0066d252 <= *(short *)(&DAT_00651254 + f.row * 0xe))) {
      f.scores[f.row] = f.scores[f.row] - 1;
    }
    if (*(short *)(f.row * 0x606 + 6 + DAT_00638ba8) == 0x87) {
      f.scores[f.row] = f.scores[f.row] + 10;
    }
row_valid_done:
    ;
  }
sort_outer_start:
  f.row = 0;
  _asm jmp sort_outer_test
sort_outer_increment:
  f.row = f.row + 1;
sort_outer_test:
  _asm cmp dword ptr [ebp - 0x1e8], 0x26
  _asm jge sort_threshold
  f.inner = 0;
  _asm jmp sort_inner_test
sort_inner_increment:
  f.inner = f.inner + 1;
sort_inner_test:
  _asm cmp dword ptr [ebp - 0x1f0], 0x26
  _asm jge sort_inner_done
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x9c]
  _asm cmp dword ptr [ebp + eax*4 - 0x98], ecx
  _asm jle sort_first_not_greater
    f.temp_time = f.times[f.inner + 1];
    f.times[f.inner + 1] = f.times[f.inner];
    f.times[f.inner] = f.temp_time;
    f.temp_swap = f.scores[f.inner + 1];
    f.scores[f.inner + 1] = f.scores[f.inner];
    f.scores[f.inner] = f.temp_swap;
    f.temp_swap = f.indices[f.inner + 1];
    f.indices[f.inner + 1] = f.indices[f.inner];
    f.indices[f.inner] = f.temp_swap;
  _asm jmp sort_inner_increment
sort_first_not_greater:
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x9c]
  _asm cmp dword ptr [ebp + eax*4 - 0x98], ecx
  _asm jne sort_no_swap
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp - 0x1f0]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x140]
  _asm cmp dword ptr [ebp + eax*4 - 0x13c], ecx
  _asm jge sort_no_swap
    f.temp_time = f.times[f.inner + 1];
    f.times[f.inner + 1] = f.times[f.inner];
    f.times[f.inner] = f.temp_time;
    f.temp_swap = f.scores[f.inner + 1];
    f.scores[f.inner + 1] = f.scores[f.inner];
    f.scores[f.inner] = f.temp_swap;
    f.temp_swap = f.indices[f.inner + 1];
    f.indices[f.inner + 1] = f.indices[f.inner];
    f.indices[f.inner] = f.temp_swap;
  _asm jmp sort_inner_increment
sort_no_swap:
  _asm jmp sort_inner_increment
sort_inner_done:
  _asm jmp sort_outer_increment
sort_threshold:
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm add eax, 4
  _asm cmp eax, dword ptr [ebp - 0x9c]
  _asm jge sort_finished
  f.scores[0] = f.scores[1] - 2;
  *(short *)(&DAT_00651254 + f.indices[0] * 0xe) = (short)f.scores[0];
  f.pass = f.pass + 1;
  _asm cmp dword ptr [ebp - 0xa0], 3
  _asm jge sort_finished
  _asm jmp sort_outer_start
sort_finished:
  for (f.inner = 0; f.inner < 0x27; f.inner = f.inner + 1) {
    *(short *)(f.indices[f.inner] * 0x606 + 0xc + DAT_00638ba8) = (short)f.inner;
  }
  for (f.final_loop = 0; f.final_loop < DAT_0066d26a; f.final_loop = f.final_loop + 1) {
    if ((*(short *)(f.final_loop * 0x606 + 6 + DAT_00638ba8) == 0x96) &&
       ((int)*(short *)(&DAT_00651254 + f.final_loop * 0xe) < DAT_0066d252 + -4)) {
      (&DAT_00647460)[f.final_loop] = (char)((rand() << 4) / 0x7fff);
      if (((&DAT_00647460)[f.final_loop] == '\0') ||
         ((((&DAT_00647460)[f.final_loop] == '\r' || ((&DAT_00647460)[f.final_loop] == '\x0e')) ||
          ((&DAT_00647460)[f.final_loop] == 'G')))) {
        (&DAT_00647460)[f.final_loop] = 10;
      }
      *(undefined2 *)(f.final_loop * 0x606 + 6 + DAT_00638ba8) = 0x82;
    }
  }
}
