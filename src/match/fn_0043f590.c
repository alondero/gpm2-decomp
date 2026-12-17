// MATCH: exact
// Oracle function at virtual address 0x0043f590. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#include <windows.h>
#undef atoi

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

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb40;
extern unsigned char DAT_006adb42;
extern unsigned char DAT_006adb44;
extern unsigned char DAT_006adb46;
extern unsigned char DAT_006adb48;
extern unsigned char DAT_006adb4a;
extern unsigned char DAT_006adb84;
extern unsigned char DAT_006dd500;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_00715090;
int FUN_0043e580(void);
int FUN_0046f700(int param_1,int param_2);
int atoi();

void FUN_0043f590(void)

{
  struct {
    int loop;
    int value;
  } s;
  
  s.loop = 0;
  if (DAT_00715090 == -1) {
    FUN_0046f700(2,8);
  }
  else if (DAT_00715090 == 0) {
    for (; s.loop < 7; s.loop = s.loop + 1) {
      s.value = atoi(&DAT_006dd500 + (s.loop + 2) * 5 * 10);
      switch(s.loop) {
      case 0:
        *(undefined2 *)(&DAT_006adb40 + DAT_0069c998 * 0xae) = (undefined2)s.value;
        *(undefined2 *)(DAT_00713cf0 + 0x20) = (undefined2)s.value;
        break;
      case 1:
        *(undefined2 *)(&DAT_006adb42 + DAT_0069c998 * 0xae) = (undefined2)s.value;
        *(undefined2 *)(DAT_00713cf0 + 0x22) = (undefined2)s.value;
        break;
      case 2:
        *(undefined2 *)(&DAT_006adb44 + DAT_0069c998 * 0xae) = (undefined2)s.value;
        *(undefined2 *)(DAT_00713cf0 + 0x24) = (undefined2)s.value;
        break;
      case 3:
        *(undefined2 *)(&DAT_006adb46 + DAT_0069c998 * 0xae) = (undefined2)s.value;
        *(undefined2 *)(DAT_00713cf0 + 0x26) = (undefined2)s.value;
        break;
      case 4:
        *(undefined2 *)(&DAT_006adb48 + DAT_0069c998 * 0xae) = (undefined2)s.value;
        *(undefined2 *)(DAT_00713cf0 + 0x28) = (undefined2)s.value;
        break;
      case 5:
        *(undefined2 *)(&DAT_006adb4a + DAT_0069c998 * 0xae) = (undefined2)s.value;
        *(undefined2 *)(DAT_00713cf0 + 0x2a) = (undefined2)s.value;
        break;
      case 6:
        (&DAT_006adb84)[DAT_0069c998 * 0xae] = (undefined1)s.value;
        *(undefined1 *)(DAT_00713cf0 + 100) = (undefined1)s.value;
        break;
      }
    }
    _asm mov eax, dword ptr DAT_0069c998
    _asm mov ecx, eax
    _asm shl eax, 3
    _asm sub eax, ecx
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm sub eax, ecx
    _asm mov ax, word ptr DAT_006adb40[eax]
    _asm and eax, 0xffff
    _asm mov ecx, dword ptr DAT_0069c998
    _asm mov edx, ecx
    _asm shl ecx, 3
    _asm sub ecx, edx
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm sub ecx, edx
    _asm mov cx, word ptr DAT_006adb42[ecx]
    _asm and ecx, 0xffff
    _asm cmp eax, ecx
    _asm jge pit_order_done
    *(undefined2 *)(&DAT_006adb42 + DAT_0069c998 * 0xae) =
         *(undefined2 *)(&DAT_006adb40 + DAT_0069c998 * 0xae);
pit_order_done:
    ;
  }
  if ((DAT_00715090 == 0) || (DAT_00715090 == 1)) {
    FUN_0043e580();
  }
}
