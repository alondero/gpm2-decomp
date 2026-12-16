// MATCH: exact
// Oracle function at virtual address 0x005268a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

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
extern short DAT_00645fe2;
extern char DAT_00645fe6;
extern short DAT_00646046;
extern short DAT_00646048;
extern short DAT_0066d26a;
extern char DAT_006dace0;
extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_004f7d80(int param_1,undefined4 param_2);
undefined4 FUN_00511610();
int FUN_005232f0(void);
int FUN_00526b00(void);
int FUN_00526d10(void);
int FUN_00527180(int param_1);
int qsort();

void FUN_005268a0(void)

{
  struct frame {
    int local_100;
    int string_ptr;
    int local_f8;
    undefined4 local_f4;
    byte abStack_f0 [232];
    size_t local_8;
  } f;
  
  f.local_f8 = 0;
  f.local_8 = 0;
  _asm jmp scan1_test
scan1_increment:
  _asm inc dword ptr [ebp - 0xf4]
scan1_test:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0xf4]
  _asm jle scan1_end
  {
    if ((*(byte *)(f.local_f8 * 0x606 + 0x514 + DAT_00638ba8) < 8) && (f.local_f8 >= 0)) {
      *(undefined4 *)((int)&f.local_f4 + f.local_8 * 6) = FUN_00527180(f.local_f8);
      f.abStack_f0[f.local_8 * 6] = (byte)f.local_f8;
      f.local_8 = f.local_8 + 1;
    }
    _asm jmp scan1_increment
  }
scan1_end:
  qsort(&f.local_f4,f.local_8,6,(void *)FUN_00511610);
  f.local_f8 = 0;
  _asm jmp scan2_test
scan2_increment:
  _asm inc dword ptr [ebp - 0xf4]
scan2_test:
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm cmp dword ptr [ebp - 4], eax
  _asm jle scan2_end
  {
    *(ushort *)(&DAT_00645fe6 + f.local_f8 * 2) = (ushort)f.abStack_f0[f.local_f8 * 6];
    if (f.abStack_f0[f.local_f8 * 6] == DAT_00645fe2) {
      DAT_00646048 = (undefined2)f.local_f8;
    }
    _asm jmp scan2_increment
  }
scan2_end:
  DAT_00646046 = (undefined2)f.local_8;
  FUN_005232f0();
  LoadStringA(DAT_006f7348,0x2687,&DAT_006dace0,0xff);
  f.string_ptr = (int)&DAT_006dace0;
  FUN_00405b30(f.string_ptr,0x1e2,0x170,0,(void *)FUN_00526b00,(void *)FUN_00526d10);
  FUN_00405c90(2);
  f.local_f8 = 0;
  _asm jmp scan3_test
scan3_increment:
  _asm inc dword ptr [ebp - 0xf4]
scan3_test:
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm cmp dword ptr [ebp - 4], eax
  _asm jle scan3_end
  {
    if (f.local_f8 >= 0xd) {
      f.local_100 = (f.local_f8 + -0xd) * 0x10;
    }
    else {
      f.local_100 = f.local_f8 << 4;
    }
    _asm push 0x10
    _asm push 0xc8
    _asm mov eax, dword ptr [ebp - 0xfc]
    _asm add eax, 0x24
    _asm push eax
    _asm xor eax, eax
    _asm cmp dword ptr [ebp - 0xf4], 0xd
    _asm setl al
    _asm dec eax
    _asm and eax, 0xcd
    _asm add eax, 0x23
    _asm sub eax, 0xa
    _asm push eax
    _asm mov eax, dword ptr [ebp - 0xf4]
    _asm push eax
    _asm call FUN_00406630
    _asm add esp, 0x14
    _asm jmp scan3_increment
  }
scan3_end:
  FUN_00406770(0);
  FUN_004f7d80(0,DAT_006e932c);
}
