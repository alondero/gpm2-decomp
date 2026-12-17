// MATCH: exact
// Oracle function at virtual address 0x0040fda0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_005caf60;
extern char DAT_005caf70;
extern char DAT_0069ced4;
extern char DAT_0069cee7;
extern short DAT_0069cefa;
extern short DAT_0069cefc;
extern short DAT_0069cefe;
extern int DAT_0069cf08;
extern char DAT_0069eb5a;
extern char DAT_0069eccc;
extern char DAT_0069f050;
extern char DAT_0069f16c;
extern char DAT_0069f16d;
extern char DAT_006ba644;
extern short DAT_006dc7e0;
extern int DAT_00715090;
extern char DAT_00715f80;
extern char DAT_007191f0;
extern char s_WAVTEST_TXT_00715b20[];
int FUN_00406830(int param_1,byte param_2);
int FUN_00406e20(byte param_1);
int FUN_00407470(void);
undefined4 FUN_00407a50(int param_1,int param_2);
int FUN_0040d630(int param_1);
int FUN_0040fbc0(void);
int FUN_00410350(void);
int FUN_004b2e70(int param_1,int param_2);
undefined4 FUN_004bf7b0(int param_1,int param_2);
int FUN_004c9950(int param_1,int param_2);

void FUN_0040fda0(void)

{
  struct frame {
    int row;
    int hfile;
    int cache1;
    int cache2;
    int inner;
  } f;
  
  f.row = 0;
  f.cache1 = (int)DAT_006dc7e0;
  f.cache2 = (int)DAT_006dc7e0;
  if (((DAT_00715090 < 5) && (0 < DAT_00715090)) || (6 < DAT_00715090)) {
    MessageBeep(0);
  }
  switch(DAT_00715090) {
  case 0:
    FUN_00406e20(0);
    FUN_0040d630(1);
    break;
  case 1:
    for (; f.row < 0x13; f.row = f.row + 1) {
      if (FUN_004bf7b0((int)DAT_006dc7e0,f.row) == 0) {
        f.inner = FUN_004c9950((int)DAT_006dc7e0,f.row);
        if (f.inner < (int)((byte)(&DAT_00715f80)[f.row] - 1)) {
          _asm mov eax, dword ptr [ebp - 4]
          _asm inc eax
          _asm movsx ecx, word ptr DAT_006dc7e0
          _asm mov edx, ecx
          _asm lea ecx, [ecx + ecx*8]
          _asm lea ecx, [edx + ecx*4]
          _asm lea ecx, [ecx + ecx*4]
          _asm lea ecx, [ecx + ecx*4]
          _asm add ecx, edx
          _asm mov edx, dword ptr [ebp - 4]
          _asm lea ecx, [edx + ecx*4 + 1]
          _asm mov edx, dword ptr [ebp - 0x14]
          _asm shl edx, 4
          _asm mov byte ptr DAT_0069f16c[ecx + edx], al
        }
      }
    }
    break;
  case 2:
    for (; f.row < 0x13; f.row = f.row + 1) {
      for (f.inner = 0; f.inner < (int)(uint)(byte)(&DAT_00715f80)[f.row]; f.inner = f.inner + 1) {
        _asm mov al, byte ptr [ebp - 4]
        _asm movsx ecx, word ptr DAT_006dc7e0
        _asm mov edx, ecx
        _asm lea ecx, [ecx + ecx*8]
        _asm lea ecx, [edx + ecx*4]
        _asm lea ecx, [ecx + ecx*4]
        _asm lea ecx, [ecx + ecx*4]
        _asm add ecx, edx
        _asm shl ecx, 2
        _asm add ecx, dword ptr [ebp - 4]
        _asm mov edx, dword ptr [ebp - 0x14]
        _asm shl edx, 4
        _asm mov byte ptr DAT_0069f16c[ecx + edx], al
      }
    }
    break;
  case 3:
    for (; f.row < 6; f.row = f.row + 1) {
      (&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.row] = 2;
    }
    break;
  case 4:
    for (; f.row < 0x13; f.row = f.row + 1) {
      *(char *)((int)&DAT_0069ced4 + f.row) = (byte)(&DAT_00715f80)[f.row] + -1;
      (&DAT_0069cee7)[f.row] = *(undefined1 *)((int)&DAT_0069ced4 + f.row);
    }
    DAT_0069cefa = 0;
    DAT_0069cefc = 0;
    DAT_0069cefe = DAT_0069cefc;
    DAT_0069cf08 = 0;
    break;
  case 6:
    FUN_00407a50((int)DAT_006dc7e0,5000000);
    FUN_00410350();
    FUN_00407470();
    break;
  case 5:
    FUN_00407a50((int)DAT_006dc7e0,-5000000);
    FUN_00410350();
    FUN_00407470();
    break;
  case 7:
    for (f.row = 0; f.row < 0x1a; f.row = f.row + 1) {
      *(undefined2 *)(&DAT_0069eccc + DAT_006dc7e0 * 0xe78 + f.row * 2) = 0xffff;
    }
    break;
  case 8:
    f.hfile = _lopen(s_WAVTEST_TXT_00715b20,0);
    _asm cmp dword ptr [ebp - 0x10], -1
    _asm jne wav_body
    _asm jmp switch_done
wav_body:
    _hread(f.hfile,&DAT_005caf70,100);
    _lclose(f.hfile);
    DAT_007191f0 = 1;
    DAT_005caf60 = 0;
    FUN_004b2e70(0x32,0);
    DAT_007191f0 = 0;
    break;
  case 9:
    for (f.row = 0; f.row < 9; f.row = f.row + 1) {
      if ((int)(byte)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + f.row] < 0x5a) {
        (&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + f.row] =
             (byte)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + f.row] + '\n';
      }
      else {
        (&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + f.row] = 100;
      }
    }
    break;
  case 10:
    DAT_006ba644 = '\x01' - (byte)DAT_006ba644;
    FUN_0040fbc0();
    FUN_00406830(10,0);
  default:
    break;
  }
switch_done:
  ;
}
