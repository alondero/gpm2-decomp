// MATCH: partial (masked 86.3%, 49 differ)
// Oracle function at virtual address 0x00485790. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned int _DAT_00645fcc;
int FUN_004039a0();
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
undefined * FUN_004087b0(int param_1);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_00527180(int param_1);
int sprintf();


void FUN_00485790(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int local_78;
  int local_74;
  int local_70;
  char local_68 [100];
  
  local_74 = 0x44;
  iVar1 = (int)*(short *)(_DAT_00645fcc * 0x606 + DAT_00638ba8);
  local_70 = iVar1 + 0x14;
  iVar2 = (int)*(short *)(_DAT_00645fcc * 0x606 + 2 + DAT_00638ba8);
  local_78 = iVar2 + 0x14;
  if (iVar1 + 0x82 >= 639) {
    local_70 = 0x211;
  }
  if (iVar2 + 0x58 >= 410) {
    local_78 = 0x156;
  }
  if (DAT_0066dc37 != '\x05') {
    local_74 = 0x34;
  }
  FUN_00409ad0(local_70,local_78,0x6e,local_74,0x700);
  FUN_00407de0(local_70,local_78,local_70 + 0x6e,local_78 + local_74,10,10,0);
  local_70 = local_70 + 3;
  if ((&DAT_0069eb3b)[*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
    DAT_006dd4f8 = 0xdc;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  uVar3 = FUN_004087b0((int)*(short *)(_DAT_00645fcc * 0x606 + 0x22 + DAT_00638ba8),local_70,
                       local_78 + 3,0);
  FUN_004039a0(uVar3);
  FUN_004039a0(&DAT_0069e0f0 +
               (uint)(byte)(&DAT_0069eb30)
                           [*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
               local_70,local_78 + 0x13,0);
  LoadStringA(DAT_006f7348,0x25e6,&DAT_006dace0,0xff);
  uVar3 = FUN_00527180(_DAT_00645fcc);
  sprintf(local_68,&DAT_006dace0,uVar3);
  FUN_004039a0(local_68,local_70,local_78 + 0x23,0);
  if (DAT_0066dc37 == '\x05') {
    if (((*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
        (*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
       (*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x86)) {
      LoadStringA(DAT_006f7348,0x3b99,&DAT_006dace0,0xff);
      sprintf(local_68,&DAT_006dace0);
    }
    else {
      LoadStringA(DAT_006f7348,0x25e7,&DAT_006dace0,0xff);
      sprintf(local_68,&DAT_006dace0,*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8) + 1);
    }
    FUN_004039a0(local_68,local_70,local_78 + 0x33,0);
  }
}
