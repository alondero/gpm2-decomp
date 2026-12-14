// MATCH: exact
// Oracle function at virtual address 0x0046ac90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_00692f70;
extern char DAT_00692fac;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_0071760c;
int FUN_004039a0();
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_0040bd30(char param_1);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_00454370(int param_1);
int FUN_004555a0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_00455db0(int param_1);
int FUN_00457b20(int param_1,int param_2);
int FUN_00457ed0(int param_1,int param_2);
int FUN_0045a1d0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004654a0(void);
int FUN_0046af70(int param_1);
int FUN_0046afe0(int param_1);
int FUN_0046d490(int param_1,int param_2);

void FUN_0046ac90(void)

{
  struct {
    int cache8;
    int cache7;
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int loop;
    int temp;
  } f;
  
  FUN_0040bd30(0x5c);
  FUN_004654a0();
  FUN_00455db0(0);
  FUN_00457ed0(4,0);
  FUN_00457b20(4,0);
  FUN_0046afe0(0);
  FUN_0046af70(0);
  FUN_0046d490(0xffffffff,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3aca,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache1,0x179,0x1c,0);
  LoadStringA(DAT_006f7348,0x3ac8,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  LoadStringA(DAT_006f7348,0x3ac8,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,0x1c0 - FUN_00407d40(f.cache2,0),0x2b,0);
  LoadStringA(DAT_006f7348,0x3ac9,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  LoadStringA(DAT_006f7348,0x3ac9,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache5,0x1c0 - FUN_00407d40(f.cache4,0),0x9f,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x1a18,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,0x1b,0x137,0);
  LoadStringA(DAT_006f7348,0x1a12,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,0x139,0x137,0);
  LoadStringA(DAT_006f7348,0x1a19,&DAT_006dace0,0xff);
  f.cache8 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache8,0xb7,0x137,0);
  FUN_00454370(0);
  FUN_0045a1d0(DAT_0069c994,DAT_0069c998,0x15b,0x19b,0);
  FUN_004555a0(0x56,0x3a,0);
  if (DAT_00645d02 == 6) {
    for (f.loop = 5; f.loop < (DAT_0071760c + 0); f.loop = f.loop + 1) {
      if (*(int *)(&DAT_00692f70 + f.loop * 0x40) == 3) {
        f.temp = *(undefined4 *)(&DAT_00692fac + f.loop * 0x40);
        *(undefined4 *)(&DAT_00692fac + f.loop * 0x40) = 0;
        FUN_0044eb90(f.loop,4);
        *(undefined4 *)(&DAT_00692fac + f.loop * 0x40) = f.temp;
      }
    }
  }
}
