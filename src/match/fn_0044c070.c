// MATCH: exact
// Oracle function at virtual address 0x0044c070. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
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

extern int DAT_0057b2ea;
extern unsigned char DAT_00589f1c;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
extern int DAT_0071eaa4;
extern char s__s____s_00717488[];
int FUN_00509ad0(LPARAM param_1);
int memset();
int sprintf();

void FUN_0044c070(void)

{
  int gg;

  undefined4 ww [50];
  int jj;
  int mm;
  char pp [200];
  
  LoadStringA(DAT_006f7348,0x3b93,&DAT_006dace0,0xff);
  gg = (int)&DAT_006dace0;
  FUN_00509ad0(gg);
  for (jj = 0; jj < (&DAT_0057b2ea)[0]; jj = jj + 1) {
    mm = 200;
    (*(int (__stdcall **)(int,int,undefined4 *,int *))(*(int *)DAT_0071eaa4 + 0x54))
              (DAT_0071eaa4,*(undefined4 *)((int)&DAT_00589f1c + jj * 0x22),ww,
               &mm);
    sprintf(pp,s__s____s_00717488,ww[2],
            &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[jj * 0xe78] * 0x14);
    FUN_00509ad0(pp);
  }
  memset(pp,0x2d,199);
  FUN_00509ad0(pp);
}
