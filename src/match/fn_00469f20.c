// MATCH: exact
// Oracle function at virtual address 0x00469f20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00715088;
int FUN_00406de0();
undefined * FUN_004087b0(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00469f20(void)

{
  struct {
    int cache;
    int loop;
    int x;
    int result;
  } f;

  f.loop = 0;
  f.x = 0x6e;
  FUN_0044ad40(1,DAT_00715088 + -1,1);
  for (; f.loop < 3; f.loop = f.loop + 1) {
    _asm mov eax, dword ptr [ebp - 0xc]
    _asm cmp dword ptr [DAT_0069c998], eax
    _asm jne color_not_current
    DAT_006dd4f8 = -0x24;
    _asm jmp color_done
color_not_current:
    DAT_006dd4f8 = 11;
color_done:
    f.result = FUN_004417d0((int)DAT_006dc7e0,f.loop) - 1;
    if (0 <= f.result) {
      FUN_00406de0(FUN_004087b0(f.result),f.x,f.loop * 0x14 + 0x28,0,(int)DAT_006dd4f8);
    }
    LoadStringA(DAT_006f7348,f.loop + 0x3ae2,&DAT_006dace0,0xff);
    f.cache = (int)&DAT_006dace0;
    FUN_00406de0(f.cache,0x14,f.loop * 0x14 + 0x28,0,(int)DAT_006dd4f8);
  }
}
