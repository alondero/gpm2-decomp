// MATCH: exact
// Oracle function at virtual address 0x0047f9b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern unsigned char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern char DAT_00718738;
extern char DAT_00718740;
extern char DAT_00718748;
extern char DAT_0071874c;
extern char DAT_00718750;
extern char DAT_00718754;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0040bd30(char param_1);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
undefined * FUN_004a63f0(undefined4 param_1,undefined4 param_2);
undefined4 FUN_004e4810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();

void FUN_0047f9b0(void)

{
  struct {
    int tail;
    int rowtext;
    int head5;
    int head4;
    int head3;
    int head2;
    int head1;
    int oils;
    int local_fc;
    uint local_f8;
    int iVar1;
    char local_f0[232];
    unsigned int local_8;
  } s;
  
  s.local_fc = 0;
  s.local_f8 = DAT_0069c998;
  s.local_8 = 0;
  FUN_0040bd30(0x46);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x25e5,&DAT_006e8a00,0xff);
  s.oils = (int)&DAT_006e8a00;
  LoadStringA(DAT_006f7348,0x3b3c,&DAT_006dace0,0xff);
  s.head1 = (int)&DAT_006dace0;
  FUN_004e4810(s.head1,s.oils,0x5f,100);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1fab,&DAT_006dace0,0xff);
  s.head2 = (int)&DAT_006dace0;
  FUN_004039a0(s.head2,100,0x86,0);
  LoadStringA(DAT_006f7348,0x1fac,&DAT_006dace0,0xff);
  s.head3 = (int)&DAT_006dace0;
  FUN_004039a0(s.head3,200,0x86,0);
  LoadStringA(DAT_006f7348,0x1fad,&DAT_006dace0,0xff);
  s.head4 = (int)&DAT_006dace0;
  FUN_004039a0(s.head4,0x129,0x86,0);
  LoadStringA(DAT_006f7348,0x1fae,&DAT_006dace0,0xff);
  s.head5 = (int)&DAT_006dace0;
  FUN_004039a0(s.head5,0x18d,0x86,0);
  for (; (s.local_fc < 10 && (s.local_f8 < 0x16)); s.local_fc = s.local_fc + 1, s.local_f8 = s.local_f8 + 1) {
    s.iVar1 = s.local_fc * 0x14 + 0x9b;
    if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.local_f8] == 0xff) {
      DAT_006dd4f8 = 0xb;
      LoadStringA(DAT_006f7348,8000,&DAT_006dace0,0xff);
      s.rowtext = (int)&DAT_006dace0;
      FUN_004039a0(s.rowtext,100,s.iVar1,0);
      FUN_004039a0(&DAT_00718738,0x129,s.iVar1,0);
      FUN_004039a0(&DAT_00718740,0x18d,s.iVar1,0);
    }
    else {
      DAT_006dd4f8 = 0xdc;
      FUN_004039a0((&PTR_s_Alonso_Oil_0071e380)
                   [(byte)(&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.local_f8]],100,s.iVar1,0);
      FUN_004a61e0(&DAT_00718748,
                   ((uint *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.local_f8] /
                   (uint)(byte)(&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + s.local_f8],0x129,s.iVar1,0);
      sprintf(s.local_f0,&DAT_0071874c,(uint)(byte)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + s.local_f8]);
      FUN_004039a0(s.local_f0,0x18d,s.iVar1,0);
    }
    sprintf(s.local_f0,&DAT_00718750,(char)s.local_f8 + 0x41);
    FUN_004039a0(s.local_f0,200,s.iVar1,0);
  }
  DAT_006dd4f8 = 0xb;
  for (s.local_f8 = 0; s.local_f8 < 0x16; s.local_f8 = s.local_f8 + 1) {
    if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.local_f8] != 0xff) {
      s.local_8 = s.local_8 + (((int *)((int)&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.local_f8] *
                          (uint)(byte)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + s.local_f8]) /
                          (uint)(byte)(&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + s.local_f8];
    }
  }
  LoadStringA(DAT_006f7348,0x1f4a,&DAT_006dace0,0xff);
  s.tail = (int)&DAT_006dace0;
  sprintf(s.local_f0,s.tail,FUN_004a63f0(&DAT_00718754,s.local_8));
  FUN_004039a0(s.local_f0,100,0x176,0);
}
