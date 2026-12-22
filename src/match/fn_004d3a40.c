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
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char mechanic_names;
extern unsigned char team_names;
extern unsigned char engine_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char driver_names;
extern unsigned char commercial_manager_names;
extern unsigned char text_colour;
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
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
char * trim_name(char *param_1, char *param_2);
int sprintf();

void FUN_004d3a40(void)
{
    unsigned char gg [100];
    unsigned char ww [100];
    unsigned char jj [100];
    int mm;
    char pp [100];

    mm = 0x2d;
    fill_area(0x140, 0x37, 0x104, 0x104, 10);
    text_colour = 0xb;
    switch(page_choice_2) {
    case 0:
        mm = mm + 0xf;
        draw_text(&team_names + (unsigned int)teams[page_choice_3].name * 0x14, 0x145,
            mm, 0);
        sprintf(pp, s_Times_Cheated__d_0071a2a8, (unsigned int)teams[page_choice_3].times_cheated);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        trim_name(&engine_names + (unsigned int)teams[page_choice_3].engine * 0x14, jj);
        trim_name(&engine_names + (unsigned int)teams[page_choice_3].previous_engine * 0x14, ww)
            ;
        trim_name(&engine_names + (unsigned int)teams[page_choice_3].older_engine * 0x14, gg)
            ;
        mm = mm + 0xf;
        draw_text(s_Engine__0071a2bc, 0x145, mm, 0);
        sprintf(pp, s_curr__d__s__0071a2c4, (unsigned int)teams[page_choice_3].engine,
            jj);
        mm = mm + 0xf;
        draw_text(pp, 0x163, mm, 0);
        sprintf(pp, s___1___d__s__0071a2d0, (unsigned int)teams[page_choice_3].previous_engine,
            ww);
        mm = mm + 0xf;
        draw_text(pp, 0x163, mm, 0);
        sprintf(pp, s___2___d__s__0071a2dc, (unsigned int)teams[page_choice_3].older_engine,
            gg);
        mm = mm + 0xf;
        draw_text(pp, 0x163, mm, 0);
        sprintf(pp, s_Team_morale__d_0071a2e8, (unsigned int)teams[page_choice_3].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Cash_in_bank__ld_0071a2f8,
            teams[page_choice_3].cash);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Loan_amount__ld_0071a30c,
            teams[page_choice_3].loan);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Borrow__ld_0071a31c, teams[page_choice_3].loan_borrow);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Repay__ld_0071a328, teams[page_choice_3].loan_repay);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Successive_wins__d_0071a334, (unsigned int)teams[page_choice_3].successive_wins
            );
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        mm = mm + 0xf;
        draw_text(s_Car_speeds__0071a348, 0x145, mm, 0);
        draw_number((int)*(short *)(&DAT_006907e0 + page_choice_3 * 0x24), 400, mm, 0);
        draw_number((int)*(short *)(&DAT_00680f90 + page_choice_3 * 0x24), 0x1ae, mm, 0);
        mm = mm + 0xf;
        draw_number((int)*(short *)(&DAT_006907ec + page_choice_3 * 0x24), 400, mm, 0);
        draw_number((int)*(short *)(&DAT_00680f9c + page_choice_3 * 0x24), 0x1ae, mm, 0);
        mm = mm + 0xf;
        draw_number((int)*(short *)(&DAT_006907f8 + page_choice_3 * 0x24), 400, mm, 0);
        draw_number((int)*(short *)(&DAT_00680fa8 + page_choice_3 * 0x24), 0x1ae, mm, 0);
        sprintf(pp, s_MU_points__Race____ld_R_D____ld_0071a354,
            teams[page_choice_3].mechanics.available,
            teams[page_choice_3].mechanics.output);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 1:
        mm = mm + 0xf;
        draw_text(&designer_names + page_choice_3 * 0x14, 0x145, mm, 0);
        draw_text(&team_names + (char)designers[page_choice_3].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a378,
            designers[page_choice_3].salary,
            designers[page_choice_3].contract_length);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a394,
            designers[page_choice_3].race_bonus,
            designers[page_choice_3].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a3b8,
            (int)designers[page_choice_3].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a3cc,
            (int)designers[page_choice_3].assistants[4],
            (int)designers[page_choice_3].assistants[3],
            (int)designers[page_choice_3].assistants[2],
            (int)designers[page_choice_3].assistants[1],
            (int)designers[page_choice_3].assistants[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a3fc,
            designers[page_choice_3].assistant_salary[4],
            designers[page_choice_3].assistant_salary[3],
            designers[page_choice_3].assistant_salary[2],
            designers[page_choice_3].assistant_salary[1],
            designers[page_choice_3].assistant_salary[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 2:
        mm = mm + 0xf;
        draw_text(&engineer_names + page_choice_3 * 0x14, 0x145, mm, 0);
        draw_text(&team_names + (char)engineers[page_choice_3].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a434,
            engineers[page_choice_3].salary,
            engineers[page_choice_3].contract_length);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a450,
            engineers[page_choice_3].race_bonus,
            engineers[page_choice_3].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a474,
            (int)engineers[page_choice_3].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a488,
            (int)engineers[page_choice_3].assistants[4],
            (int)engineers[page_choice_3].assistants[3],
            (int)engineers[page_choice_3].assistants[2],
            (int)engineers[page_choice_3].assistants[1],
            (int)engineers[page_choice_3].assistants[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a4b8,
            engineers[page_choice_3].assistant_salary[4],
            engineers[page_choice_3].assistant_salary[3],
            engineers[page_choice_3].assistant_salary[2],
            engineers[page_choice_3].assistant_salary[1],
            engineers[page_choice_3].assistant_salary[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 3:
        mm = mm + 0xf;
        draw_text(&commercial_manager_names + page_choice_3 * 0x14, 0x145, mm, 0);
        draw_text(&team_names + (char)commercial_managers[page_choice_3].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a4f0,
            commercial_managers[page_choice_3].salary,
            commercial_managers[page_choice_3].contract_length);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a50c,
            commercial_managers[page_choice_3].race_bonus,
            commercial_managers[page_choice_3].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a530,
            (int)commercial_managers[page_choice_3].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a544,
            (int)commercial_managers[page_choice_3].assistants[4],
            (int)commercial_managers[page_choice_3].assistants[3],
            (int)commercial_managers[page_choice_3].assistants[2],
            (int)commercial_managers[page_choice_3].assistants[1],
            (int)commercial_managers[page_choice_3].assistants[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a574,
            commercial_managers[page_choice_3].assistant_salary[4],
            commercial_managers[page_choice_3].assistant_salary[3],
            commercial_managers[page_choice_3].assistant_salary[2],
            commercial_managers[page_choice_3].assistant_salary[1],
            commercial_managers[page_choice_3].assistant_salary[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 4:
        mm = mm + 0xf;
        draw_text(&mechanic_names + page_choice_3 * 0x14, 0x145, mm, 0);
        draw_text(&team_names + (char)mechanics[page_choice_3].team * 0x14, 500, mm, 0);
        sprintf(pp, s_Salary__ld_for__ld_races__0071a5ac,
            mechanics[page_choice_3].salary,
            mechanics[page_choice_3].contract_length);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a5c8,
            mechanics[page_choice_3].race_bonus,
            mechanics[page_choice_3].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Dept__morale____d__0071a5ec,
            (int)mechanics[page_choice_3].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a600,
            (int)mechanics[page_choice_3].assistants[4],
            (int)mechanics[page_choice_3].assistants[3],
            (int)mechanics[page_choice_3].assistants[2],
            (int)mechanics[page_choice_3].assistants[1],
            (int)mechanics[page_choice_3].assistants[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_str_0071a630,
            mechanics[page_choice_3].assistant_salary[4],
            mechanics[page_choice_3].assistant_salary[3],
            mechanics[page_choice_3].assistant_salary[2],
            mechanics[page_choice_3].assistant_salary[1],
            mechanics[page_choice_3].assistant_salary[0]);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 5:
        mm = mm + 0xf;
        draw_text(&driver_names + page_choice_3 * 0x15, 0x145, mm, 0);
        draw_text(&team_names + (unsigned int)drivers[page_choice_3].team * 0x14, 500,
            mm, 0);
        sprintf(pp, s_Salary__ld_for__d_races__0071a668,
            drivers[page_choice_3].salary,
            (unsigned int)drivers[page_choice_3].contract_races);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a684,
            drivers[page_choice_3].race_bonus,
            drivers[page_choice_3].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Morale____d__0071a6a8, (int)(char)drivers[page_choice_3].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 6:
        mm = mm + 0xf;
        draw_text(&driver_names + (page_choice_3 + 0x10) * 0x15, 0x145, mm, 0);
        draw_text(&team_names + (unsigned int)drivers[page_choice_3 + 16].team * 0x14,
            500, mm, 0);
        sprintf(pp, s_Salary__ld_for__d_races__0071a6b8,
            drivers[page_choice_3 + 16].salary,
            (unsigned int)drivers[page_choice_3 + 16].contract_races);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a6d4,
            drivers[page_choice_3 + 16].race_bonus,
            drivers[page_choice_3 + 16].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Morale____d__0071a6f8,
            (int)(char)drivers[page_choice_3 + 16].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    case 7:
        mm = mm + 0xf;
        draw_text(&driver_names + (page_choice_3 + 0x20) * 0x15, 0x145, mm, 0);
        draw_text(&team_names + (unsigned int)drivers[page_choice_3 + 32].team * 0x14,
            500, mm, 0);
        sprintf(pp, s_Salary__ld_for__d_races__0071a708,
            drivers[page_choice_3 + 32].salary,
            (unsigned int)drivers[page_choice_3 + 32].contract_races);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Bonus__race___ld__Bonus_champ____0071a724,
            drivers[page_choice_3 + 32].race_bonus,
            drivers[page_choice_3 + 32].championship_bonus);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        sprintf(pp, s_Morale____d__0071a748,
            (int)(char)drivers[page_choice_3 + 32].morale);
        mm = mm + 0xf;
        draw_text(pp, 0x145, mm, 0);
        break;
    }
    show_area(0x140, 0x37, 0x244, 0x104);
}
