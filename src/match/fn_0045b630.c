// MATCH: exact
// Oracle function at virtual address 0x0045b630. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b4781;
extern unsigned char DAT_006b4782;
extern unsigned char DAT_006b4783;
extern unsigned char DAT_006b4784;
extern unsigned char DAT_006b4785;
extern unsigned char DAT_006b4786;
extern unsigned char DAT_006b4787;
extern unsigned char DAT_006b4788;
extern unsigned char DAT_006b4789;
extern unsigned char DAT_006b478a;
extern unsigned char DAT_006b478b;
extern unsigned char DAT_006b478c;
extern unsigned char DAT_006b478d;
extern unsigned char DAT_006b478e;
extern unsigned char DAT_006b478f;
extern unsigned char DAT_006b4790;
extern unsigned char DAT_006b4791;
extern unsigned char DAT_006b4792;
extern unsigned char *PTR_DAT_0071d6d0;
extern unsigned char *PTR_DAT_0071d940;
extern unsigned char *PTR_DAT_0071dfc0;
extern unsigned char *PTR_DAT_0071e058;
extern unsigned char *PTR_s_238mm_0071d610;
extern unsigned char *PTR_s_Conventional_0071e1a0;
extern unsigned char *PTR_s_DVS_Blue_0071dc80;
extern unsigned char *PTR_s_Dynamax_0071d440;
extern unsigned char *PTR_s_Eibach_0071d7c0;
extern unsigned char *PTR_s_Fourtrax_100_0071dba0;
extern unsigned char *PTR_s_Revol_0071d8a8;
extern unsigned char *PTR_s_Schek_100_0071d530;
extern unsigned char *PTR_s_Single_0071ddf8;
extern unsigned char *PTR_s_Single_0071dea0;
extern unsigned char *PTR_s_Standard_0071dd50;
extern unsigned char *PTR_s_Tank_100__0071e110;
extern unsigned char *PTR_s_Very_High_0071df40;

undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5)

{
  undefined *local_8;
  
  switch(param_3) {
  case 0:
    local_8 = (&PTR_s_DVS_Blue_0071dc80)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4780)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 1:
    local_8 = (&PTR_s_238mm_0071d610)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4781)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 2:
    local_8 = (&PTR_DAT_0071d6d0)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4782)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 3:
    local_8 = (&PTR_s_Eibach_0071d7c0)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4783)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 4:
    local_8 = (&PTR_s_Dynamax_0071d440)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4784)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 5:
    local_8 = (&PTR_s_Fourtrax_100_0071dba0)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4785)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 6:
    local_8 = (&PTR_s_Schek_100_0071d530)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4786)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 8:
    local_8 = PTR_s_Schek_100_0071d530;
    *param_5 = (uint)(byte)(&DAT_006b4787)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 7:
    local_8 = (&PTR_s_Revol_0071d8a8)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b4788)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 9:
    local_8 = PTR_s_Schek_100_0071d530;
    *param_5 = (uint)(byte)(&DAT_006b4789)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 10:
    local_8 = (&PTR_s_Tank_100__0071e110)[param_4];
    *param_5 = (uint)(byte)(&DAT_006b478a)[param_2 * 0x90 + param_1 * 0x1b0];
    break;
  case 0xb:
    *param_5 = (uint)(byte)(&DAT_006b478b)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_DAT_0071d940)[param_4];
    break;
  case 0xc:
    *param_5 = (uint)(byte)(&DAT_006b478c)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_s_Standard_0071dd50)[param_4];
    break;
  case 0xd:
    *param_5 = (uint)(byte)(&DAT_006b478d)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_s_Single_0071ddf8)[param_4];
    break;
  case 0xe:
    *param_5 = (uint)(byte)(&DAT_006b478e)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_s_Single_0071dea0)[param_4];
    break;
  case 0xf:
    *param_5 = (uint)(byte)(&DAT_006b478f)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_s_Very_High_0071df40)[param_4];
    break;
  case 0x10:
    *param_5 = (uint)(byte)(&DAT_006b4790)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_DAT_0071dfc0)[param_4];
    break;
  case 0x11:
    *param_5 = (uint)(byte)(&DAT_006b4791)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_DAT_0071e058)[param_4];
    break;
  case 0x12:
    *param_5 = (uint)(byte)(&DAT_006b4792)[param_2 * 0x90 + param_1 * 0x1b0];
    local_8 = (&PTR_s_Conventional_0071e1a0)[param_4];
    break;
  }
  return local_8;
}
