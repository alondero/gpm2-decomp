// MATCH: exact
// Oracle function at virtual address 0x0047a1a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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

extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
extern char s_spons_bleftarm_edy_007185b8[];
extern char s_spons_brghtarm_edy_007185f0[];
extern char s_spons_car_top1_edy_00718568[];
extern char s_spons_chin1_edy_00718530[];
extern char s_spons_fwings_edy_0071862c[];
extern char s_spons_general_edy_00718654[];
extern char s_spons_legs_gen_edy_00718590[];
extern char s_spons_rearwing_edy_00718554[];
extern char s_spons_shldr_edy_007185cc[];
extern char s_spons_shlderrt_edy_007185dc[];
extern char s_spons_trghtarm_edy_00718604[];
extern char s_spons_rghtwing_edy_00718640[];
extern char s_spons_sidecar_edy_0071857c[];
extern char s_spons_sidecrsh_edy_00718618[];
extern char s_spons_tleftarm_edy_007185a4[];
extern char s_spons_topcrsh_edy_00718540[];
extern char s_spons_visor_edy_00718520[];
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int strcpy();

void FUN_0047a1a0(int param_1,undefined4 param_2,undefined4 param_3)

{
  char local_40 [60];
  
  switch(param_1) {
  case 0:
    strcpy(local_40,s_spons_visor_edy_00718520);
    break;
  case 1:
    strcpy(local_40,s_spons_chin1_edy_00718530);
    break;
  case 2:
    strcpy(local_40,s_spons_topcrsh_edy_00718540);
    break;
  case 3:
    strcpy(local_40,s_spons_rearwing_edy_00718554);
    break;
  case 4:
    strcpy(local_40,s_spons_car_top1_edy_00718568);
    break;
  case 5:
    strcpy(local_40,s_spons_sidecar_edy_0071857c);
    break;
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
    strcpy(local_40,s_spons_legs_gen_edy_00718590);
    break;
  case 0xd:
  case 0x11:
    strcpy(local_40,s_spons_tleftarm_edy_007185a4);
    break;
  case 0xe:
    strcpy(local_40,s_spons_bleftarm_edy_007185b8);
    break;
  case 0xf:
  case 0x10:
    strcpy(local_40,s_spons_shldr_edy_007185cc);
    break;
  strcpy(local_40,s_spons_shlderrt_edy_007185dc);
  break;
  case 0x12:
    strcpy(local_40,s_spons_brghtarm_edy_007185f0);
    break;
  strcpy(local_40,s_spons_trghtarm_edy_00718604);
  break;
  case 0x13:
    strcpy(local_40,s_spons_sidecrsh_edy_00718618);
    break;
  case 0x14:
  case 0x15:
    strcpy(local_40,s_spons_fwings_edy_0071862c);
    break;
  strcpy(local_40,s_spons_rghtwing_edy_00718640);
  break;
  default:
    strcpy(local_40,s_spons_general_edy_00718654);
    break;
  }
  FUN_00403460(local_40,param_3,
               *(int *)(&DAT_00718098 + param_1 * 4) * *(int *)(&DAT_00718040 + param_1 * 4) &
               0xffff,param_2);
}
