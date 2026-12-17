// MATCH: exact
// Oracle function at virtual address 0x005300e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069cf30;
extern short DAT_0069d23c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c784;
extern char DAT_0071c790;
extern char s__d__d_0071c788[];
extern char s_lastpit_pcx_0071c778[];
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
undefined * FUN_004087b0(int param_1);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00519640(void);
int sprintf();

void FUN_005300e0(void)

{
  struct frame {
    int ycalc;
    int cache10;
    int cache9;
    int cache8;
    int cache7;
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    char *record;
    int row;
    int y;
    int x;
    char text[100];
  } f;
  
  FUN_00411d80(s_lastpit_pcx_0071c778,4);
  FUN_00519640();
  DAT_006dd4f8 = 10;
  LoadStringA(DAT_006f7348,0x3b14,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_00403d00(f.cache1,0x140,0x3f,9);
  DAT_006dd4f8 = 0xe0;
  LoadStringA(DAT_006f7348,0x3b14,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_00403d00(f.cache2,0x140,0x3d,9);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,7,0x88,0);
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache4,0x145,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache5,0x8e,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,0x1cc,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9b,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,0xe4,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9b,&DAT_006dace0,0xff);
  f.cache8 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache8,0x223,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
  f.cache9 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache9,0x125,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
  f.cache10 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache10,0x263,0x88,0);
  DAT_006dd4f8 = 0xb;
  f.record = &DAT_0069cf30;
  DAT_006dd4f8 = 0xb;
  f.row = 0;
  goto row_test;
row_increment:
  f.row = f.row + 1;
row_test:
  _asm movsx eax, word ptr DAT_0069d23c
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jle row_done
    f.x = f.row < 0xd ? 7 : 0x145;
    f.ycalc = f.row < 0xd ? f.row << 4 : (f.row - 0xd) << 4;
    f.y = f.ycalc + 0x98;
    sprintf(f.text,&DAT_0071c784,f.row + 1);
    FUN_004039a0(f.text,f.x,f.y,0);
    FUN_004039a0(FUN_004087b0((int)*(short *)(f.record + 2)),f.x + 0x16,f.y,0);
    FUN_004039a0(&DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[*(short *)(f.record + 4) * 0xe78] * 0x14,
                 f.x + 0x87,f.y,0);
    sprintf(f.text,s__d__d_0071c788,(int)*(short *)(f.record + 10),(int)*(short *)(f.record + 0xc));
    FUN_004039a0(f.text,f.x + 0xdf,f.y,0);
    sprintf(f.text,&DAT_0071c790,(int)*(short *)(f.record + 0xe));
    FUN_004039a0(f.text,f.x + 0x11f,f.y,0);
    f.record = f.record + 0x1a;
  goto row_increment;
row_done:
  ;
}
