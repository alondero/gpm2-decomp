// MATCH: exact
// Oracle function at virtual address 0x00477030. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994[];
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00717e68;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined4 FUN_00464e40(undefined4 param_1);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);

void FUN_00477030(void)

{
  struct {
    int local_10;
    int local_c;
    int iVar1;
  } s;
  
  for (s.local_c = 0, s.local_10 = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
    if ((s.local_c != (DAT_006dc7e0 + 0)) && ((&DAT_0069eb3b)[s.local_c * 0xe78] != '\x02')) {
      if (FUN_00464e40(s.local_c) == 0) {
        if (s.local_c == DAT_0069c994[0] + 0) {
          DAT_006dd4f8 = 0xdc;
        }
        else {
          DAT_006dd4f8 = 0xb;
        }
        s.iVar1 = s.local_10 * 0x10 + 0x6e;
        s.local_10 = s.local_10 + 1;
        FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[s.local_c * 0xe78] * 0x14,0x32,s.iVar1,
                     0);
        FUN_004039a0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[s.local_c * 0xe78]],0xa0,
                     s.iVar1,0);
        FUN_004a61e0(&DAT_00717e68,(6 - (uint)(byte)(&DAT_0069eb50)[s.local_c * 0xe78]) * 10000,0x125,
                     s.iVar1,0);
      }
    }
  }
}
