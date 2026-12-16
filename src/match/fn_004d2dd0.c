// MATCH: exact
// Oracle function at virtual address 0x004d2dd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern char DAT_0069dc50;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb31;
extern char DAT_006aceb0;
extern char DAT_006b10e0;
extern char DAT_006b1620;
extern char DAT_006b30e0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_0071a004;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern unsigned char *PTR_s_Side_Pods_0071d35c;
extern char s_1__DRIVER_AIDS_0071a070[];
extern char s_2__INTERNAL_PARTS_0071a080[];
extern char s_3__EXTERNAL_PARTS_0071a094[];
extern char s_4__EXIT_0071a0a8[];
extern char s_Animate_0071a284[];
extern char s_Ballast_0071a110[];
extern char s_ENTER_PASSWORD_0071a014[];
extern char s_Filename_0071a258[];
extern char s_Frames_0071a274[];
extern char s_Height_0071a26c[];
extern char s_Import_0071a27c[];
extern char s_MANAGER_0071a00c[];
extern char s_Next____0071a234[];
extern char s_OPTION_13___CAR_EXTERNALS_0071a12c[];
extern char s_OPTION_13___CAR_INTERNALS_0071a0f4[];
extern char s_OPTION_13___COMMERCIAL_0071a1a4[];
extern char s_OPTION_13___DESIGNERS_0071a174[];
extern char s_OPTION_13___DRIVERS__page_1__0071a1d4[];
extern char s_OPTION_13___DRIVERS__page_2__0071a1f4[];
extern char s_OPTION_13___DRIVERS__page_3__0071a214[];
extern char s_OPTION_13___DRIVER_AIDS_0071a0c8[];
extern char s_OPTION_13___ENGINEERS_0071a18c[];
extern char s_OPTION_13___MAIN_MENU_0071a058[];
extern char s_OPTION_13___MECHANIC_0071a1bc[];
extern char s_OPTION_13___RAW_EDY_IMPORT_0071a23c[];
extern char s_OPTION_13___SYSTEM_SECURITY_00719fe8[];
extern char s_OPTION_13___TEAM_DATA_0071a15c[];
extern char s_Please_enter_your_password__0071a03c[];
extern char s_Please_select_1_to_4_0071a0b0[];
extern char s_Return_to_main_menu_0071a0e0[];
extern char s_Return_to_main_menu_0071a118[];
extern char s_Return_to_main_menu_0071a148[];
extern char s_Width_0071a264[];
extern char s_str_0071a024[];
extern char s_str_0071a02c[];
extern char s_str_0071a034[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004d38a0(int param_1,int param_2);

void FUN_004d2dd0(undefined4 param_1)

{
  int local_8;
  
  local_8 = 0;
  DAT_006dd4f8 = 0xb;
  switch(param_1) {
  case 0:
    FUN_004039a0(s_OPTION_13___SYSTEM_SECURITY_00719fe8,0xfa,0x23,0);
    FUN_004039a0(&DAT_0071a004,0x96,0x50,0);
    FUN_004039a0(s_MANAGER_0071a00c,0x96,0x6e,0);
    FUN_004039a0(s_ENTER_PASSWORD_0071a014,0x96,0x8c,0);
    FUN_004039a0(s_str_0071a024,0x122,0x50,0);
    FUN_004039a0(s_str_0071a02c,0x122,0x6e,0);
    FUN_004039a0(s_str_0071a034,0x122,0x8c,0);
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,0x15e,0x50
                 ,0);
    FUN_004039a0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[DAT_006dc7e0 * 0xe78]],
                 0x15e,0x6e,0);
    FUN_004039a0(s_Please_enter_your_password__0071a03c,0x96,0xd7,0);
    break;
  case 1:
    FUN_004039a0(s_OPTION_13___MAIN_MENU_0071a058,0xfa,0x23,0);
    FUN_004039a0(s_1__DRIVER_AIDS_0071a070,200,0x50,0);
    FUN_004039a0(s_2__INTERNAL_PARTS_0071a080,200,100,0);
    FUN_004039a0(s_3__EXTERNAL_PARTS_0071a094,200,0x78,0);
    FUN_004039a0(s_4__EXIT_0071a0a8,200,0x8c,0);
    FUN_004039a0(s_Please_select_1_to_4_0071a0b0,0x1b8,300,0);
    break;
  case 2:
    FUN_004039a0(s_OPTION_13___DRIVER_AIDS_0071a0c8,0xfa,0x23,0);
    for (; local_8 < 9; local_8 = local_8 + 1) {
      FUN_004037b0(local_8 + 1,200,local_8 * 0x14 + 0x50,0);
      FUN_004039a0((&PTR_s_Active_Suspension_0071e6f8)[local_8],0xdc,local_8 * 0x14 + 0x50,0);
      FUN_004d38a0(local_8,0);
    }
    FUN_004039a0(s_Return_to_main_menu_0071a0e0,0x1b8,300,0);
    break;
  case 3:
    FUN_004039a0(s_OPTION_13___CAR_INTERNALS_0071a0f4,0xfa,0x23,0);
    for (; local_8 < 0xb; local_8 = local_8 + 1) {
      FUN_004037b0(local_8 + 1,200,local_8 * 0x14 + 0x50,0);
      if (local_8 == 10) {
        FUN_004039a0(s_Ballast_0071a110,0xdc,local_8 * 0x14 + 0x50,0);
      }
      else {
        FUN_004039a0((&PTR_s_Electrical_System_0071d330)[local_8],0xdc,local_8 * 0x14 + 0x50,0);
      }
      FUN_004d38a0(local_8,0);
    }
    FUN_004039a0(s_Return_to_main_menu_0071a118,0x1b8,300,0);
    break;
  case 4:
    FUN_004039a0(s_OPTION_13___CAR_EXTERNALS_0071a12c,0xfa,0x23,0);
    for (; local_8 < 6; local_8 = local_8 + 1) {
      FUN_004037b0(local_8 + 1,200,local_8 * 0x14 + 0x50,0);
      FUN_004039a0((&PTR_s_Side_Pods_0071d35c)[local_8],0xdc,local_8 * 0x14 + 0x50,0);
      FUN_004d38a0(local_8,0);
    }
    FUN_004039a0(s_Return_to_main_menu_0071a148,0x1b8,300,0);
    break;
  case 10:
    switch(DAT_0069c998) {
    case 0:
      FUN_004039a0(s_OPTION_13___TEAM_DATA_0071a15c,0xfa,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[local_8 * 0xe78] * 0x14,100,
                     local_8 * 0xf + 0x3c,0);
      }
      break;
    case 1:
      FUN_004039a0(s_OPTION_13___DESIGNERS_0071a174,0xfa,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_006b10e0 + local_8 * 0x14,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    case 2:
      FUN_004039a0(s_OPTION_13___ENGINEERS_0071a18c,0xfa,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_006aceb0 + local_8 * 0x14,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    case 3:
      FUN_004039a0(s_OPTION_13___COMMERCIAL_0071a1a4,0xfa,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_006b30e0 + local_8 * 0x14,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    case 4:
      FUN_004039a0(s_OPTION_13___MECHANIC_0071a1bc,0xfa,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_0069dc50 + local_8 * 0x14,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    case 5:
      FUN_004039a0(s_OPTION_13___DRIVERS__page_1__0071a1d4,0xe6,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_006b1620 + local_8 * 0x15,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    case 6:
      FUN_004039a0(s_OPTION_13___DRIVERS__page_2__0071a1f4,0xe6,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_006b1620 + (local_8 + 0x10) * 0x15,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    case 7:
      FUN_004039a0(s_OPTION_13___DRIVERS__page_3__0071a214,0xe6,0x23,0);
      for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004039a0(&DAT_006b1620 + (local_8 + 0x20) * 0x15,100,local_8 * 0xf + 0x3c,0);
      }
      break;
    }
    FUN_004039a0(s_Next____0071a234,100,local_8 * 0xf + 0x3c,0);
    FUN_00427b70(0x140,0x37,0x104,0x104,10);
    break;
  case 0xb:
    FUN_004039a0(s_OPTION_13___RAW_EDY_IMPORT_0071a23c,0xfa,0x23,0);
    FUN_00427b70(0xe6,0x3c,0x168,0xfa,0xe);
    FUN_004039a0(s_Filename_0071a258,0x32,0x8c,0);
    FUN_004039a0(s_Width_0071a264,0x32,0xaa,0);
    FUN_004039a0(s_Height_0071a26c,0x32,200,0);
    FUN_004039a0(s_Frames_0071a274,0x32,0xe6,0);
    FUN_004039a0(s_Import_0071a27c,0x32,0x104,0);
    FUN_004039a0(s_Animate_0071a284,0x32,0x122,0);
    break;
  }
}
