// MATCH: exact
// Oracle function at virtual address 0x004db9d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071a894;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427c40(undefined4 param_1,int param_2,int param_3,undefined1 param_4);
char * FUN_00477ad0(char *param_1,char *param_2);
undefined * FUN_004a63f0(undefined4 param_1,undefined4 param_2);
int sprintf();

void FUN_004db9d0(int param_1)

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
    undefined1 local_104[52];
    int local_d0;
    char local_cc[200];
  } f;
  
  f.local_d0 = 0x7c;
  LoadStringA(DAT_006f7348,0xfe8,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  sprintf(f.local_cc,f.cache1,
          FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[param_1 * 0xe78]],
                       f.local_104));
  FUN_004039a0(f.local_cc,0x78,f.local_d0,0);
  f.local_d0 = f.local_d0 + 0x10;
  LoadStringA(DAT_006f7348,0xfe6,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache2,0x78,100,0);
  LoadStringA(DAT_006f7348,0xfe7,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,0x78,0x57,0);
  LoadStringA(DAT_006f7348,0xfe9,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  sprintf(f.local_cc,f.cache4,
          FUN_004a63f0(&DAT_0071a894,
                       *(undefined4 *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)));
  f.local_d0 = f.local_d0 + 0x10;
  FUN_004039a0(f.local_cc,0x78,f.local_d0,0);
  LoadStringA(DAT_006f7348,0xfea,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  sprintf(f.local_cc,f.cache5,
          &DAT_006b65f0 + *(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c) * 0x94);
  f.local_d0 = f.local_d0 + 0x10;
  FUN_004039a0(f.local_cc,0x78,f.local_d0,0);
  LoadStringA(DAT_006f7348,0xfec,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_00427c40(f.cache6,0x122,f.local_d0 + 0x20,0xb);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0xfec,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,0x122,f.local_d0 + 0x32,0);
  f.local_d0 = f.local_d0 + 0x40;
  LoadStringA(DAT_006f7348,0xfed,&DAT_006dace0,0xff);
  f.cache8 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache8,0x78,f.local_d0,0);
}
