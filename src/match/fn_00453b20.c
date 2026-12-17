// MATCH: exact
// Oracle function at virtual address 0x00453b20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069f16c;
extern int DAT_006dc704;
extern char s_part_part10_edy_00717708[];
extern char s_part_part_d_edy_007176f8[];
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);
byte * FUN_004c9950(int param_1,int param_2);
int sprintf();

void FUN_00453b20(void)

{
  struct {
    int loop;
    int value;
    char text[20];
  } f;
  for (f.loop = 0; f.loop < 8; f.loop = f.loop + 1) {
    sprintf(f.text,s_part_part_d_edy_007176f8,f.loop);
    if (DAT_00645d02 == 6) {
      f.value = (int)FUN_004c9950(DAT_0069c994,f.loop);
      _asm mov eax, dword ptr [DAT_0069c994]
      _asm mov ecx, eax
      _asm lea eax, [eax + eax*8]
      _asm lea eax, [ecx + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm add eax, ecx
      _asm mov ecx, dword ptr [ebp - 0x1c]
      _asm shl ecx, 4
      _asm lea eax, [ecx + eax*4]
      _asm mov ecx, dword ptr [ebp - 0x18]
      _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
      _asm and eax, 0xff
      _asm mov dword ptr [ebp - 0x18], eax
    }
    else {
      f.value = FUN_00456dc0(DAT_0069c994,DAT_0069c998,f.loop,0,2);
    }
    FUN_00403460(f.text,f.loop * 0x14a0 + DAT_006dc704,0x14a0,f.value);
  }
  FUN_00403460(s_part_part10_edy_00717708,DAT_006dc704 + 0xa500,0x14a0,FUN_00456dc0(DAT_0069c994,DAT_0069c998,10,0,2));
}
