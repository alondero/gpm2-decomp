// MATCH: exact
// Oracle function at virtual address 0x004508f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_00690a04;
extern int DAT_00692f64;
extern int DAT_00692f68;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
extern unsigned char DAT_00692f9c;
extern unsigned char DAT_00692fac;
extern int DAT_00695ef4;
extern int DAT_00695f0c;
extern unsigned char DAT_006b4748;
extern unsigned char DAT_006b4757;
extern int DAT_006e932c;
extern int DAT_0071760c;
extern int DAT_00717614;
extern int _DAT_006909f8;
int FUN_0044e9c0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044fce0(void);
int FUN_00450a70(void);


void FUN_004508f0(int param_1,int param_2)

{
  int local_8;
  
  local_8 = 0;
  DAT_00690a04 = 1;
  FUN_00450a70();
  if (DAT_006b4757 == '\x01') {
    while ((local_8 < 10 && ((uint)(byte)(&DAT_006b4748)[local_8] != 0xfa))) {
      FUN_0044e9c0((byte)(&DAT_006b4748)[local_8] + 0xc9,local_8 * 0x14,param_1,0x14,0x14);
      *(uint *)(&DAT_00692f90 + (DAT_0071760c + -1) * 0x40) =
           (uint)(byte)(&DAT_006b4748)[local_8] * 2 + 1;
      *(int *)(&DAT_00692f94 + (DAT_0071760c + -1) * 0x40) =
           *(int *)(&DAT_00692f90 + (DAT_0071760c + -1) * 0x40) + -1;
      if (param_2 != 0) {
        *(uint *)(&DAT_00692fac + (DAT_0071760c + -1) * 0x40) =
             *(uint *)(&DAT_00692fac + (DAT_0071760c + -1) * 0x40) | 2;
      }
      local_8 = local_8 + 1;
    }
    local_8 = FUN_0044fce0();
    if ((local_8 != 9999) && (200 < *(int *)(&DAT_00692f9c + local_8 * 0x40))) {
      DAT_00695ef4 = *(int *)(&DAT_00692f9c + local_8 * 0x40) + -0xc9;
      DAT_00695f0c = DAT_00695ef4;
      _DAT_006909f8 = local_8;
      SetTimer(DAT_006e932c,0xc,500,(TIMERPROC)0x0);
      DAT_00692f64 = *(undefined4 *)(&DAT_00692f74 + local_8 * 0x40);
      DAT_00692f68 = *(undefined4 *)(&DAT_00692f78 + local_8 * 0x40);
      DAT_00717614 = 1;
    }
  }
}
