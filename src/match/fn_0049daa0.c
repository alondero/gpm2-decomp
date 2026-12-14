// MATCH: exact
// Oracle function at virtual address 0x0049daa0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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
extern short DAT_00638cf0;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069f621;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char DAT_00718948;
extern char s___2d___2d___3d_0071894c[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004f5fd0(void);
int sprintf();
int strcpy();

void FUN_0049daa0(void)

{
  struct {
    int cache;
    int driver;
    int dead;
    int y;
    char text[100];
    int loop;
  } f;
  
  f.dead = (int)DAT_00638cf0;
  f.y = 0x20;
  for (f.loop = 0; f.loop < 3; f.loop = f.loop + 1) {
    f.driver = (int)(char)(&DAT_0069f621)[DAT_00638cf0 * 0xe78 + f.loop];
    if (f.driver >= 0) {
      f.y = f.y + 0xf;
      FUN_00427b70(0x1e,f.y,0x104,0xf,0xb);
      FUN_004039a0(FUN_004087b0((int)*(short *)(f.driver * 0x606 + 0x22 + DAT_00638ba8)),0x2e,f.y,0);
      FUN_004039a0(&DAT_0069e0f0 +
                   (uint)(byte)(&DAT_0069eb30)
                               [*(short *)(f.driver * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,0x9f,
                   f.y,0);
      if (*(short *)(f.driver * 0x606 + 0x4fc + DAT_00638ba8) == 9999) {
        LoadStringA(DAT_006f7348,0x2672,&DAT_006dace0,0xff);
        f.cache = (int)&DAT_006dace0;
        strcpy(f.text,f.cache);
        FUN_004039a0(&DAT_00718948,0x21,f.y,0);
      }
      else {
        FUN_004037b0(*(short *)(f.driver * 0x606 + 0x502 + DAT_00638ba8) + 1,0x21,f.y,0);
        sprintf(f.text,s___2d___2d___3d_0071894c,
                (int)*(short *)(f.driver * 0x606 + 0x4fc + DAT_00638ba8),
                (int)*(short *)(f.driver * 0x606 + 0x4fe + DAT_00638ba8),
                (int)*(short *)(f.driver * 0x606 + 0x500 + DAT_00638ba8));
      }
      FUN_004039a0(f.text,0xd8,f.y,0);
    }
  }
  FUN_004f5fd0();
}
