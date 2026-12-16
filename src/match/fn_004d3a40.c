// MATCH: exact
// Oracle function at virtual address 0x004d3a40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00680f90;
extern unsigned char DAT_00680f9c;
extern unsigned char DAT_00680fa8;
extern unsigned char DAT_006907e0;
extern unsigned char DAT_006907ec;
extern unsigned char DAT_006907f8;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d252;
extern unsigned char DAT_0069d256;
extern unsigned char DAT_0069d25a;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d260;
extern unsigned char DAT_0069d262;
extern unsigned char DAT_0069d264;
extern unsigned char DAT_0069d266;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_0069d26c;
extern unsigned char DAT_0069d270;
extern unsigned char DAT_0069d274;
extern unsigned char DAT_0069d278;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb39;
extern unsigned char DAT_0069eb3a;
extern unsigned char DAT_0069f132;
extern unsigned char DAT_0069f136;
extern unsigned char DAT_0069f2a0;
extern unsigned char DAT_0069f2a5;
extern unsigned char DAT_0069f2a7;
extern unsigned char DAT_0069f4e0;
extern unsigned char DAT_0069f4e4;
extern unsigned char DAT_0069f4e8;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac4fe;
extern unsigned char DAT_006ac500;
extern unsigned char DAT_006ac502;
extern unsigned char DAT_006ac504;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ac50a;
extern unsigned char DAT_006ac50e;
extern unsigned char DAT_006ac512;
extern unsigned char DAT_006ac516;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad16e;
extern unsigned char DAT_006ad170;
extern unsigned char DAT_006ad172;
extern unsigned char DAT_006ad174;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006ad17a;
extern unsigned char DAT_006ad17e;
extern unsigned char DAT_006ad182;
extern unsigned char DAT_006ad186;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb36;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d42;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d4e;
extern unsigned char DAT_006b3d50;
extern unsigned char DAT_006b3d52;
extern unsigned char DAT_006b3d54;
extern unsigned char DAT_006b3d56;
extern unsigned char DAT_006b3d5a;
extern unsigned char DAT_006b3d5e;
extern unsigned char DAT_006b3d62;
extern unsigned char DAT_006b3d66;
extern unsigned char DAT_006dd4f8;
extern char s_Bonus__race___ld__Bonus_champ____0071a394[];
extern char s_Bonus__race___ld__Bonus_champ____0071a450[];
extern char s_Bonus__race___ld__Bonus_champ____0071a50c[];
extern char s_Bonus__race___ld__Bonus_champ____0071a5c8[];
extern char s_Bonus__race___ld__Bonus_champ____0071a684[];
extern char s_Bonus__race___ld__Bonus_champ____0071a6d4[];
extern char s_Bonus__race___ld__Bonus_champ____0071a724[];
extern char s_Borrow__ld_0071a31c[];
extern char s_Car_speeds__0071a348[];
extern char s_Cash_in_bank__ld_0071a2f8[];
extern char s_Dept__morale____d__0071a3b8[];
extern char s_Dept__morale____d__0071a474[];
extern char s_Dept__morale____d__0071a530[];
extern char s_Dept__morale____d__0071a5ec[];
extern char s_Engine__0071a2bc[];
extern char s_Loan_amount__ld_0071a30c[];
extern char s_MU_points__Race____ld_R_D____ld_0071a354[];
extern char s_Morale____d__0071a6a8[];
extern char s_Morale____d__0071a6f8[];
extern char s_Morale____d__0071a748[];
extern char s_Repay__ld_0071a328[];
extern char s_Salary__ld_for__d_races__0071a668[];
extern char s_Salary__ld_for__d_races__0071a6b8[];
extern char s_Salary__ld_for__d_races__0071a708[];
extern char s_Salary__ld_for__ld_races__0071a378[];
extern char s_Salary__ld_for__ld_races__0071a434[];
extern char s_Salary__ld_for__ld_races__0071a4f0[];
extern char s_Salary__ld_for__ld_races__0071a5ac[];
extern char s_Successive_wins__d_0071a334[];
extern char s_Team_morale__d_0071a2e8[];
extern char s_Times_Cheated__d_0071a2a8[];
extern char s___1___d__s__0071a2d0[];
extern char s___2___d__s__0071a2dc[];
extern char s_curr__d__s__0071a2c4[];
extern char s_str_0071a3cc[];
extern char s_str_0071a3fc[];
extern char s_str_0071a488[];
extern char s_str_0071a4b8[];
extern char s_str_0071a544[];
extern char s_str_0071a574[];
extern char s_str_0071a600[];
extern char s_str_0071a630[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
char * FUN_00477ad0(char *param_1,char *param_2);
int sprintf();

void FUN_004d3a40(void)

{
  undefined1 gg [100];
  undefined1 ww [100];
  undefined1 jj [100];
  int mm;
  char pp [100];
  
  mm = 0x2d;
  FUN_00427b70(0x140,0x37,0x104,0x104,10);
  DAT_006dd4f8 = 0xb;
  switch(DAT_0069c998) {
  case 0:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0069c99c * 0xe78] * 0x14,0x145,
                 mm,0);
    sprintf(pp,s_Times_Cheated__d_0071a2a8,(uint)(byte)(&DAT_0069f2a0)[DAT_0069c99c * 0xe78]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    FUN_00477ad0(&DAT_0069e890 + (uint)(byte)(&DAT_0069eb35)[DAT_0069c99c * 0xe78] * 0x14,jj);
    FUN_00477ad0(&DAT_0069e890 + (uint)(byte)(&DAT_0069eb39)[DAT_0069c99c * 0xe78] * 0x14,ww)
    ;
    FUN_00477ad0(&DAT_0069e890 + (uint)(byte)(&DAT_0069eb3a)[DAT_0069c99c * 0xe78] * 0x14,gg)
    ;
    mm = mm + 0xf;
    FUN_004039a0(s_Engine__0071a2bc,0x145,mm,0);
    sprintf(pp,s_curr__d__s__0071a2c4,(uint)(byte)(&DAT_0069eb35)[DAT_0069c99c * 0xe78],
            jj);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x163,mm,0);
    sprintf(pp,s___1___d__s__0071a2d0,(uint)(byte)(&DAT_0069eb39)[DAT_0069c99c * 0xe78],
            ww);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x163,mm,0);
    sprintf(pp,s___2___d__s__0071a2dc,(uint)(byte)(&DAT_0069eb3a)[DAT_0069c99c * 0xe78],
            gg);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x163,mm,0);
    sprintf(pp,s_Team_morale__d_0071a2e8,(uint)(byte)(&DAT_0069f2a5)[DAT_0069c99c * 0xe78]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Cash_in_bank__ld_0071a2f8,
            *(undefined4 *)(&DAT_0069f4ec + DAT_0069c99c * 0xe78));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Loan_amount__ld_0071a30c,
            *(undefined4 *)(&DAT_0069f4e0 + DAT_0069c99c * 0xe78));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Borrow__ld_0071a31c,*(undefined4 *)(&DAT_0069f4e4 + DAT_0069c99c * 0xe78));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Repay__ld_0071a328,*(undefined4 *)(&DAT_0069f4e8 + DAT_0069c99c * 0xe78));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Successive_wins__d_0071a334,(uint)(byte)(&DAT_0069f2a7)[DAT_0069c99c * 0xe78]
           );
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    mm = mm + 0xf;
    FUN_004039a0(s_Car_speeds__0071a348,0x145,mm,0);
    FUN_004037b0((int)*(short *)(&DAT_006907e0 + DAT_0069c99c * 0x24),400,mm,0);
    FUN_004037b0((int)*(short *)(&DAT_00680f90 + DAT_0069c99c * 0x24),0x1ae,mm,0);
    mm = mm + 0xf;
    FUN_004037b0((int)*(short *)(&DAT_006907ec + DAT_0069c99c * 0x24),400,mm,0);
    FUN_004037b0((int)*(short *)(&DAT_00680f9c + DAT_0069c99c * 0x24),0x1ae,mm,0);
    mm = mm + 0xf;
    FUN_004037b0((int)*(short *)(&DAT_006907f8 + DAT_0069c99c * 0x24),400,mm,0);
    FUN_004037b0((int)*(short *)(&DAT_00680fa8 + DAT_0069c99c * 0x24),0x1ae,mm,0);
    sprintf(pp,s_MU_points__Race____ld_R_D____ld_0071a354,
            *(undefined4 *)(&DAT_0069f136 + DAT_0069c99c * 0xe78),
            *(undefined4 *)(&DAT_0069f132 + DAT_0069c99c * 0xe78));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 1:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_006b10e0 + DAT_0069c99c * 0x14,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (char)(&DAT_006b3d31)[DAT_0069c99c * 0x4c] * 0x14,500,mm,0);
    sprintf(pp,s_Salary__ld_for__ld_races__0071a378,
            *(undefined4 *)(&DAT_006b3d34 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006b3d38 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a394,
            *(undefined4 *)(&DAT_006b3d44 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006b3d48 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Dept__morale____d__0071a3b8,
            (int)*(short *)(&DAT_006b3d42 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a3cc,
            (int)*(short *)(&DAT_006b3d54 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006b3d52 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006b3d50 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006b3d4e + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006b3d4c + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a3fc,
            *(undefined4 *)(&DAT_006b3d66 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006b3d62 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006b3d5e + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006b3d5a + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006b3d56 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 2:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_006aceb0 + DAT_0069c99c * 0x14,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (char)(&DAT_006ac4e1)[DAT_0069c99c * 0x4c] * 0x14,500,mm,0);
    sprintf(pp,s_Salary__ld_for__ld_races__0071a434,
            *(undefined4 *)(&DAT_006ac4e4 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ac4e8 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a450,
            *(undefined4 *)(&DAT_006ac4f4 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ac4f8 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Dept__morale____d__0071a474,
            (int)*(short *)(&DAT_006ac4f2 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a488,
            (int)*(short *)(&DAT_006ac504 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ac502 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ac500 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ac4fe + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ac4fc + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a4b8,
            *(undefined4 *)(&DAT_006ac516 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ac512 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ac50e + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ac50a + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ac506 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 3:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_006b30e0 + DAT_0069c99c * 0x14,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (char)(&DAT_0069d241)[DAT_0069c99c * 0x4e] * 0x14,500,mm,0);
    sprintf(pp,s_Salary__ld_for__ld_races__0071a4f0,
            *(undefined4 *)(&DAT_0069d244 + DAT_0069c99c * 0x4e),
            *(undefined4 *)(&DAT_0069d248 + DAT_0069c99c * 0x4e));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a50c,
            *(undefined4 *)(&DAT_0069d256 + DAT_0069c99c * 0x4e),
            *(undefined4 *)(&DAT_0069d25a + DAT_0069c99c * 0x4e));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Dept__morale____d__0071a530,
            (int)*(short *)(&DAT_0069d252 + DAT_0069c99c * 0x4e));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a544,
            (int)*(short *)(&DAT_0069d266 + DAT_0069c99c * 0x4e),
            (int)*(short *)(&DAT_0069d264 + DAT_0069c99c * 0x4e),
            (int)*(short *)(&DAT_0069d262 + DAT_0069c99c * 0x4e),
            (int)*(short *)(&DAT_0069d260 + DAT_0069c99c * 0x4e),
            (int)*(short *)(&DAT_0069d25e + DAT_0069c99c * 0x4e));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a574,
            *(undefined4 *)(&DAT_0069d278 + DAT_0069c99c * 0x4e),
            *(undefined4 *)(&DAT_0069d274 + DAT_0069c99c * 0x4e),
            *(undefined4 *)(&DAT_0069d270 + DAT_0069c99c * 0x4e),
            *(undefined4 *)(&DAT_0069d26c + DAT_0069c99c * 0x4e),
            *(undefined4 *)(&DAT_0069d268 + DAT_0069c99c * 0x4e));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 4:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_0069dc50 + DAT_0069c99c * 0x14,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (char)(&DAT_006ad151)[DAT_0069c99c * 0x4c] * 0x14,500,mm,0);
    sprintf(pp,s_Salary__ld_for__ld_races__0071a5ac,
            *(undefined4 *)(&DAT_006ad154 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ad158 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a5c8,
            *(undefined4 *)(&DAT_006ad164 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ad168 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Dept__morale____d__0071a5ec,
            (int)*(short *)(&DAT_006ad162 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a600,
            (int)*(short *)(&DAT_006ad174 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ad172 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ad170 + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ad16e + DAT_0069c99c * 0x4c),
            (int)*(short *)(&DAT_006ad16c + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_str_0071a630,
            *(undefined4 *)(&DAT_006ad186 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ad182 + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ad17e + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ad17a + DAT_0069c99c * 0x4c),
            *(undefined4 *)(&DAT_006ad176 + DAT_0069c99c * 0x4c));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 5:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_006b1620 + DAT_0069c99c * 0x15,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_006adb21)[DAT_0069c99c * 0xae] * 0x14,500,
                 mm,0);
    sprintf(pp,s_Salary__ld_for__d_races__0071a668,
            *(undefined4 *)(&DAT_006adb24 + DAT_0069c99c * 0xae),
            (uint)(byte)(&DAT_006adb28)[DAT_0069c99c * 0xae]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a684,
            *(undefined4 *)(&DAT_006adb38 + DAT_0069c99c * 0xae),
            *(undefined4 *)(&DAT_006adb3c + DAT_0069c99c * 0xae));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Morale____d__0071a6a8,(int)(char)(&DAT_006adb36)[DAT_0069c99c * 0xae]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 6:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_006b1620 + (DAT_0069c99c + 0x10) * 0x15,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_006adb21)[(DAT_0069c99c + 0x10) * 0xae] * 0x14,
                 500,mm,0);
    sprintf(pp,s_Salary__ld_for__d_races__0071a6b8,
            *(undefined4 *)(&DAT_006adb24 + (DAT_0069c99c + 0x10) * 0xae),
            (uint)(byte)(&DAT_006adb28)[(DAT_0069c99c + 0x10) * 0xae]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a6d4,
            *(undefined4 *)(&DAT_006adb38 + (DAT_0069c99c + 0x10) * 0xae),
            *(undefined4 *)(&DAT_006adb3c + (DAT_0069c99c + 0x10) * 0xae));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Morale____d__0071a6f8,
            (int)(char)(&DAT_006adb36)[(DAT_0069c99c + 0x10) * 0xae]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  case 7:
    mm = mm + 0xf;
    FUN_004039a0(&DAT_006b1620 + (DAT_0069c99c + 0x20) * 0x15,0x145,mm,0);
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_006adb21)[(DAT_0069c99c + 0x20) * 0xae] * 0x14,
                 500,mm,0);
    sprintf(pp,s_Salary__ld_for__d_races__0071a708,
            *(undefined4 *)(&DAT_006adb24 + (DAT_0069c99c + 0x20) * 0xae),
            (uint)(byte)(&DAT_006adb28)[(DAT_0069c99c + 0x20) * 0xae]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Bonus__race___ld__Bonus_champ____0071a724,
            *(undefined4 *)(&DAT_006adb38 + (DAT_0069c99c + 0x20) * 0xae),
            *(undefined4 *)(&DAT_006adb3c + (DAT_0069c99c + 0x20) * 0xae));
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    sprintf(pp,s_Morale____d__0071a748,
            (int)(char)(&DAT_006adb36)[(DAT_0069c99c + 0x20) * 0xae]);
    mm = mm + 0xf;
    FUN_004039a0(pp,0x145,mm,0);
    break;
  }
  FUN_0044d6a0(0x140,0x37,0x244,0x104);
}
