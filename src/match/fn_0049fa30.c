// MATCH: exact
// Oracle function at virtual address 0x0049fa30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned short DAT_0066e508;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0();
int FUN_00407d40(int param_1,undefined4 param_2);
undefined * FUN_004087b0(int param_1);
int FUN_004a0a20(int param_1);

void FUN_0049fa30(void)

{
  struct {
    int final_output;
    int final_measure;
    int second_output;
    int second_measure;
    int first_output;
    int first_measure;
    int row;
    int car;
    int row_count;
    int y;
  } f;

  f.row = 0;
  f.y = 0x20;
  if ((DAT_0066e508 & 8) != 0) {
    f.row_count = 3;
  }
  else {
    f.row_count = 6;
  }
  DAT_006dd4f8 = 10;
  _asm jmp row_loop_test
row_loop_increment:
  f.row = f.row + 1;
row_loop_test:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 8], eax
  _asm jle row_loop_done
  {
    f.y = f.y + 0xf;
    f.car = FUN_004a0a20(f.row);
    FUN_004039a0(FUN_004087b0((int)*(short *)(f.car * 0x606 + 0x22 + DAT_00638ba8)),0x2e,f.y,0);
    LoadStringA(DAT_006f7348,0x1c02,&DAT_006dace0,0xff);
    f.first_measure = (int)&DAT_006dace0;
    LoadStringA(DAT_006f7348,0x1c02,&DAT_006dace0,0xff);
    f.first_output = (int)&DAT_006dace0;
    FUN_004039a0(f.first_output,0x11c - FUN_00407d40(f.first_measure,0),f.y,0);
    FUN_004039a0(&DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)
                             [*(short *)(f.car * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,0x9f,
                 f.y,0);
    if (f.row != 0) {
      LoadStringA(DAT_006f7348,0x1c03,&DAT_006dace0,0xff);
      f.second_measure = (int)&DAT_006dace0;
      LoadStringA(DAT_006f7348,0x1c03,&DAT_006dace0,0xff);
      f.second_output = (int)&DAT_006dace0;
      FUN_004039a0(f.second_output,0x10e - FUN_00407d40(f.second_measure,0),f.y,0);
    }
    FUN_004037b0(f.row + 1,0x21,f.y,0);
  }
  _asm jmp row_loop_increment
row_loop_done:
  LoadStringA(DAT_006f7348,0x1c04,&DAT_006dace0,0xff);
  f.final_measure = (int)&DAT_006dace0;
  LoadStringA(DAT_006f7348,0x1c04,&DAT_006dace0,0xff);
  f.final_output = (int)&DAT_006dace0;
  FUN_004039a0(f.final_output,0x10e - FUN_00407d40(f.final_measure,0),0x2f,0);
}
