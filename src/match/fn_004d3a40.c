// MATCH: exact
// Oracle function at virtual address 0x004d3a40.

#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char DAT_00680f90;
extern unsigned char DAT_00680f9c;
extern unsigned char DAT_00680fa8;
extern unsigned char DAT_006907e0;
extern unsigned char DAT_006907ec;
extern unsigned char DAT_006907f8;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b30e0;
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
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
char * FUN_00477ad0(char *param_1, char *param_2);
int sprintf();

void FUN_004d3a40(void)
{
    unsigned char gg [100];
    unsigned char ww [100];
    unsigned char jj [100];
    int mm;
    char pp [100];

    mm = 0x2d;
    FUN_00427b70(0x140, 0x37, 0x104, 0x104, 10);
    DAT_006dd4f8 = 0xb;
    switch(DAT_0069c998) {
    case 0:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)teams[DAT_0069c99c].name * 0x14, 0x145,
            mm, 0);
        sprintf(pp, s_Times_Cheated__d_0071a2a8, (unsigned int)teams[DAT_0069c99c].times_cheated);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        FUN_00477ad0(&DAT_0069e890 + (unsigned int)teams[DAT_0069c99c].engine * 0x14, jj);
        FUN_00477ad0(&DAT_0069e890 + (unsigned int)teams[DAT_0069c99c].previous_engine * 0x14, ww)
            ;
        FUN_00477ad0(&DAT_0069e890 + (unsigned int)teams[DAT_0069c99c].older_engine * 0x14, gg)
            ;
        mm = mm + 0xf;
        FUN_004039a0(s_Engine__0071a2bc, 0x145, mm, 0);
        sprintf(pp, s_curr__d__s__0071a2c4, (unsigned int)teams[DAT_0069c99c].engine,
            jj);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x163, mm, 0);
        sprintf(pp, s___1___d__s__0071a2d0, (unsigned int)teams[DAT_0069c99c].previous_engine,
            ww);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x163, mm, 0);
        sprintf(pp, s___2___d__s__0071a2dc, (unsigned int)teams[DAT_0069c99c].older_engine,
            gg);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x163, mm, 0);
        sprintf(pp, s_Team_morale__d_0071a2e8, (unsigned int)teams[DAT_0069c99c].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Cash_in_bank__ld_0071a2f8,
            teams[DAT_0069c99c].cash);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Loan_amount__ld_0071a30c,
            teams[DAT_0069c99c].loan);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Borrow__ld_0071a31c, teams[DAT_0069c99c].loan_borrow);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Repay__ld_0071a328, teams[DAT_0069c99c].loan_repay);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Successive_wins__d_0071a334, (unsigned int)teams[DAT_0069c99c].successive_wins
            );
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        mm = mm + 0xf;
        FUN_004039a0(s_Car_speeds__0071a348, 0x145, mm, 0);
        FUN_004037b0((int)*(short *)(&DAT_006907e0 + DAT_0069c99c * 0x24), 400, mm, 0);
        FUN_004037b0((int)*(short *)(&DAT_00680f90 + DAT_0069c99c * 0x24), 0x1ae, mm, 0);
        mm = mm + 0xf;
        FUN_004037b0((int)*(short *)(&DAT_006907ec + DAT_0069c99c * 0x24), 400, mm, 0);
        FUN_004037b0((int)*(short *)(&DAT_00680f9c + DAT_0069c99c * 0x24), 0x1ae, mm, 0);
        mm = mm + 0xf;
        FUN_004037b0((int)*(short *)(&DAT_006907f8 + DAT_0069c99c * 0x24), 400, mm, 0);
        FUN_004037b0((int)*(short *)(&DAT_00680fa8 + DAT_0069c99c * 0x24), 0x1ae, mm, 0);
        sprintf(pp, s_MU_points__Race____ld_R_D____ld_0071a354,
            teams[DAT_0069c99c].mechanics.available,
            teams[DAT_0069c99c].mechanics.output);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 1:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_006b10e0 + DAT_0069c99c * 0x14, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (char)designers[DAT_0069c99c].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a378,
            designers[DAT_0069c99c].salary,
            designers[DAT_0069c99c].contract_length);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a394,
            designers[DAT_0069c99c].race_bonus,
            designers[DAT_0069c99c].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a3b8,
            (int)designers[DAT_0069c99c].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a3cc,
            (int)designers[DAT_0069c99c].assistants[4],
            (int)designers[DAT_0069c99c].assistants[3],
            (int)designers[DAT_0069c99c].assistants[2],
            (int)designers[DAT_0069c99c].assistants[1],
            (int)designers[DAT_0069c99c].assistants[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a3fc,
            designers[DAT_0069c99c].assistant_salary[4],
            designers[DAT_0069c99c].assistant_salary[3],
            designers[DAT_0069c99c].assistant_salary[2],
            designers[DAT_0069c99c].assistant_salary[1],
            designers[DAT_0069c99c].assistant_salary[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 2:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_006aceb0 + DAT_0069c99c * 0x14, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (char)engineers[DAT_0069c99c].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a434,
            engineers[DAT_0069c99c].salary,
            engineers[DAT_0069c99c].contract_length);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a450,
            engineers[DAT_0069c99c].race_bonus,
            engineers[DAT_0069c99c].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a474,
            (int)engineers[DAT_0069c99c].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a488,
            (int)engineers[DAT_0069c99c].assistants[4],
            (int)engineers[DAT_0069c99c].assistants[3],
            (int)engineers[DAT_0069c99c].assistants[2],
            (int)engineers[DAT_0069c99c].assistants[1],
            (int)engineers[DAT_0069c99c].assistants[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a4b8,
            engineers[DAT_0069c99c].assistant_salary[4],
            engineers[DAT_0069c99c].assistant_salary[3],
            engineers[DAT_0069c99c].assistant_salary[2],
            engineers[DAT_0069c99c].assistant_salary[1],
            engineers[DAT_0069c99c].assistant_salary[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 3:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_006b30e0 + DAT_0069c99c * 0x14, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (char)commercial_managers[DAT_0069c99c].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a4f0,
            commercial_managers[DAT_0069c99c].salary,
            commercial_managers[DAT_0069c99c].contract_length);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a50c,
            commercial_managers[DAT_0069c99c].race_bonus,
            commercial_managers[DAT_0069c99c].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a530,
            (int)commercial_managers[DAT_0069c99c].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a544,
            (int)commercial_managers[DAT_0069c99c].assistants[4],
            (int)commercial_managers[DAT_0069c99c].assistants[3],
            (int)commercial_managers[DAT_0069c99c].assistants[2],
            (int)commercial_managers[DAT_0069c99c].assistants[1],
            (int)commercial_managers[DAT_0069c99c].assistants[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a574,
            commercial_managers[DAT_0069c99c].assistant_salary[4],
            commercial_managers[DAT_0069c99c].assistant_salary[3],
            commercial_managers[DAT_0069c99c].assistant_salary[2],
            commercial_managers[DAT_0069c99c].assistant_salary[1],
            commercial_managers[DAT_0069c99c].assistant_salary[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 4:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_0069dc50 + DAT_0069c99c * 0x14, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (char)mechanics[DAT_0069c99c].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a5ac,
            mechanics[DAT_0069c99c].salary,
            mechanics[DAT_0069c99c].contract_length);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a5c8,
            mechanics[DAT_0069c99c].race_bonus,
            mechanics[DAT_0069c99c].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a5ec,
            (int)mechanics[DAT_0069c99c].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a600,
            (int)mechanics[DAT_0069c99c].assistants[4],
            (int)mechanics[DAT_0069c99c].assistants[3],
            (int)mechanics[DAT_0069c99c].assistants[2],
            (int)mechanics[DAT_0069c99c].assistants[1],
            (int)mechanics[DAT_0069c99c].assistants[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a630,
            mechanics[DAT_0069c99c].assistant_salary[4],
            mechanics[DAT_0069c99c].assistant_salary[3],
            mechanics[DAT_0069c99c].assistant_salary[2],
            mechanics[DAT_0069c99c].assistant_salary[1],
            mechanics[DAT_0069c99c].assistant_salary[0]);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 5:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_006b1620 + DAT_0069c99c * 0x15, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)drivers[DAT_0069c99c].team * 0x14, 500,
            mm, 0);
        sprintf(pp, s_Salary__ld_for__d_races__0071a668,
            drivers[DAT_0069c99c].salary,
            (unsigned int)drivers[DAT_0069c99c].contract_races);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a684,
            drivers[DAT_0069c99c].race_bonus,
            drivers[DAT_0069c99c].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Morale____d__0071a6a8, (int)(char)drivers[DAT_0069c99c].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 6:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_006b1620 + (DAT_0069c99c + 0x10) * 0x15, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)drivers[DAT_0069c99c + 16].team * 0x14,
            500, mm, 0);
        sprintf(pp, s_Salary__ld_for__d_races__0071a6b8,
            drivers[DAT_0069c99c + 16].salary,
            (unsigned int)drivers[DAT_0069c99c + 16].contract_races);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a6d4,
            drivers[DAT_0069c99c + 16].race_bonus,
            drivers[DAT_0069c99c + 16].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Morale____d__0071a6f8,
            (int)(char)drivers[DAT_0069c99c + 16].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    case 7:
        mm = mm + 0xf;
        FUN_004039a0(&DAT_006b1620 + (DAT_0069c99c + 0x20) * 0x15, 0x145, mm, 0);
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)drivers[DAT_0069c99c + 32].team * 0x14,
            500, mm, 0);
        sprintf(pp, s_Salary__ld_for__d_races__0071a708,
            drivers[DAT_0069c99c + 32].salary,
            (unsigned int)drivers[DAT_0069c99c + 32].contract_races);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a724,
            drivers[DAT_0069c99c + 32].race_bonus,
            drivers[DAT_0069c99c + 32].championship_bonus);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        sprintf(pp, s_Morale____d__0071a748,
            (int)(char)drivers[DAT_0069c99c + 32].morale);
        mm = mm + 0xf;
        FUN_004039a0(pp, 0x145, mm, 0);
        break;
    }
    FUN_0044d6a0(0x140, 0x37, 0x244, 0x104);
}
