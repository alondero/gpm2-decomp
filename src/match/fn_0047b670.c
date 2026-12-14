// MATCH: exact
// Oracle function at virtual address 0x0047b670. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0067dc10;
extern unsigned char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern unsigned char DAT_0067dc40;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
extern unsigned char DAT_00718680;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0044ad40(int param_1,int param_2,uint param_3);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int sprintf();

void FUN_0047b670(void)

{
  uint local_34;
  int uVar1;
  int ff;
  int ss;
  char local_2c [40];
  
  local_34 = 0;
  FUN_0044ad40(2,DAT_00715088 + -1,1);
  LoadStringA(DAT_006f7348,0x18a7,&DAT_006dace0,0xff);
  ff = (int)&DAT_006dace0;
  FUN_00406de0(ff,0x14,0x1e,0,0xdc);
  for (; (int)local_34 < 10; local_34 = local_34 + 1) {
    if ((&DAT_0067dc30)[local_34] != 0xff) {
      if (DAT_0067dc25 == local_34) {
        uVar1 = 100;
      }
      else {
        uVar1 = 0xb;
      }
      FUN_00406de0((&PTR_s_Alonso_Oil_0071e380)[(byte)(&DAT_0067dc30)[local_34]],0x14,
                   local_34 * 0x12 + 0x32,0,uVar1);
      DAT_006dd4f8 = uVar1;
      FUN_004a61e0(&DAT_00718680,*(undefined4 *)(&DAT_0067dc40 + local_34 * 4),DAT_006e8eec + 0x82,
                   local_34 * 0x12 + 0x33 - 1 + DAT_006be744,0);
      LoadStringA(DAT_006f7348,0x18a8,&DAT_006dace0,0xff);
      ss = (int)&DAT_006dace0;
      sprintf(local_2c,ss,(uint)(byte)(&DAT_0067dc10)[local_34]);
      FUN_00406de0(local_2c,0xdc,local_34 * 0x12 + 0x32,0,uVar1);
    }
  }
}
