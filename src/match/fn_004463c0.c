// MATCH: exact
// Oracle function at virtual address 0x004463c0.

#include "team.h"

extern unsigned char page_text;
extern int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned char DAT_007172f8;
extern int active_control;
extern unsigned char *manager_names;
extern char s_flitest_007172e8[];
extern char s_flitest_007172f0[];
int close_panel(int param_1);
int show_main_page(void);
int FUN_00430b50(void);
int show_career_options_page(void);
int FUN_0043c3a0(void);
int show_team_logo_panel(void);
int show_select_team_panel(void);
int FUN_00449e00();
int FUN_00449e50(void);
int FUN_0046f7d0(int param_1, int param_2);
unsigned int FUN_004ed300(char *param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int _stricmp();
int strcpy();

void quick_start_page_action(void)
{
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, (char *)&page_text + 0x96);
    strcpy((&manager_names)[teams[0].manager], (char *)&page_text + 0xc8);
    switch(active_control) {
    case 0:
        break;
    case -1:
        FUN_0046f7d0(3, 4);
        break;
    case 1:
        close_panel(4);
        FUN_0043c3a0();
        FUN_00430b50();
        show_main_page();
        break;
    case 2:
        close_panel(4);
        show_career_options_page();
        break;
    case 5:
        if (_stricmp(&team_names, s_flitest_007172e8) == 0) {
            FUN_00449e00();
        }
        else {
            page_choice_1 = 0;
            page_choice_2 = 2;
            close_panel(4);
            show_team_logo_panel();
        }
        break;
    case 6:
        if (_stricmp(&team_names, s_flitest_007172f0) == 0) {
            FUN_004ed300(manager_names, &DAT_007172f8, 10, 0x9b, 0x7e, 0, (void *)FUN_00449e50);
        }
        else {
            close_panel(4);
            show_select_team_panel();
        }
        break;
    }
}
