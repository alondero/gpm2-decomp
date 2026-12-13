// MATCH: exact
// Oracle function at virtual address 0x004533b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0069c99c;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_006dace0;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Brazilian_0071e958;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int sprintf();

void FUN_004533b0(void)

{
  int cc;

  int local_d4;
  UINT local_d0;
  char local_cc [200];
  
  for (local_d4 = 0, local_d0 = DAT_0069c99c * 3 + 0x8c6; local_d4 < 3; local_d4 = local_d4 + 1) {
    LoadStringA(DAT_006f7348,local_d0,&DAT_006dace0,0xff);
  cc = (int)&DAT_006dace0;
    sprintf(local_cc,cc,
            (&PTR_s_Brazilian_0071e958)[*(short *)(&DAT_0069defe + DAT_006e8b04 * 0x20)]);
    FUN_00406de0(local_cc,0x12,local_d4 * 0x10 + 0x20,0,0xdc);
    local_d0 = local_d0 + 1;
  }
}
