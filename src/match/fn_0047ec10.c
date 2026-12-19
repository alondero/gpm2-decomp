// MATCH: partial (masked 84.4%, 60 differ)
// Oracle function at virtual address 0x0047ec10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern char DAT_0069eccc;
extern char DAT_006b2e32;
extern char DAT_006b2e40;
extern int DAT_006b7430;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern char DAT_00717ec8;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *PTR_s_Brazil_0071e800;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
undefined4 FUN_0047e350(int param_1,uint param_2);
int FUN_0047f0a0(int param_1);
int FUN_0047f1a0(int param_1);
int FUN_0047f320(int param_1,int param_2);
undefined4 FUN_004e4810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0047ec10(void)

{
  int iVar1;
  int local_20;
  int local_1c;
  int local_14;
  int local_c;
  int local_8;
  
  local_20 = 0;
  local_1c = DAT_0069c994;
  FUN_0040bd30(0xd);
  FUN_0047f0a0(0);
  FUN_0047f1a0(0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1f41,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x32,0x87,0);
  LoadStringA(DAT_006f7348,0x1f42,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x8c,0x87,0);
  LoadStringA(DAT_006f7348,0x1f43,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0xdc,0x87,0);
  LoadStringA(DAT_006f7348,0x1f44,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x13a,0x87,0);
  LoadStringA(DAT_006f7348,0x1f45,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,500,0x87,0);
  for (; (local_20 < 10 && (local_1c < 0x1a)); local_1c = local_1c + 1) {
    FUN_0047f320(local_20,0);
    iVar1 = local_20 * 0x14 + 0x9b;
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((&PTR_s_Alonso_Oil_0071e380)[(&DAT_006b7430)[local_1c]],0x32,iVar1,0);
    local_c = 0x89;
    for (local_8 = 0; local_8 < 5 - *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[local_1c] * 0x1a);
        local_8 = local_8 + 1) {
      FUN_004091c0(0,local_c,local_20 * 0x14 + 0x9c,0x10,0x10,DAT_006dc704 + 0xa500);
      local_c = local_c + 0xe;
    }
    FUN_004039a0((&PTR_s_Brazil_0071e800)
                 [*(short *)(&DAT_006b2e32 + (&DAT_006b7430)[local_1c] * 0x1a)],0xdc,iVar1,0);
    iVar1 = FUN_0047e350((int)DAT_006dc7e0,(&DAT_006b7430)[local_1c],0x10);
    if (iVar1 == 0) {
      local_14 = 0;
    }
    else if (*(int *)(&DAT_00717ec8 +
                     *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[local_1c] * 0x1a) * 4) == 0) {
      local_14 = 9;
    }
    else {
      local_14 = (int)((int)
                       (unsigned int)
                       ((uint)*(ushort *)
                               (&DAT_0069eccc + (&DAT_006b7430)[local_1c] * 2 + DAT_006dc7e0 * 0xe78
                               ) * 10) /
                      (int)
                      *(int *)(&DAT_00717ec8 +
                              *(short *)(&DAT_006b2e40 + (&DAT_006b7430)[local_1c] * 0x1a) * 4));
      if (local_14 >= 9) {
        local_14 = 9;
      }
      if (local_14 < 1) {
        local_14 = 0;
      }
    }
    FUN_004039a0((&PTR_s_xxxxxxxxxx_00716050)[local_14],0x1eb,local_20 * 0x14 + 0x9d,0);
    local_20 = local_20 + 1;
  }
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x26a2,&DAT_006e8a00,0xff);
  LoadStringA(DAT_006f7348,0x3b3c,&DAT_006dace0,0xff);
  FUN_004e4810(&DAT_006dace0,&DAT_006e8a00,0x1e,0x40);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1f46,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x1e,0x50,0);
  LoadStringA(DAT_006f7348,0x1f47,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x1e,0x60,0);
  LoadStringA(DAT_006f7348,0x1f48,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x1e,0x70,0);
}
