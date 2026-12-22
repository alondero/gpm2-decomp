// MATCH: exact
// Oracle function at virtual address 0x0043d3a0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#include <windows.h>
#undef strcat

extern unsigned char new_game_is_open;
extern int page_choice_1;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern int app_instance;
extern unsigned char page_background;
extern int panel_control;
extern unsigned char DAT_00717054;
extern unsigned char DAT_00717058;
extern unsigned char DAT_00717078;
extern char s_GPM2MICP_INI_0071705c[];
extern char s_GPM_PATHS_00717080[];
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s__defaults_gcf_0071708c[];
extern char s_c__mps_gpm2_0071706c[];
extern char s_gptmp__tm_00717048[];
int close_panel(int flags);
int show_main_page(void);
int load_team_logo();
int name_every_chassis(void);
int set_up_new_game(void);
int show_winning_points_panel(void);
int show_customise_engine_panel(int choice);
int show_race_calendar_page(void);
int return_to_teams_panel();
int show_swap_drivers_panel(void);
unsigned int show_time_control_panel(void);
int start_time_limit(void);
int show_customise_drivers_panel(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int save_or_load(int mode, char *name);
int strcat();

void customise_game_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        char * text3;
        char * text2;
        char * text1;
        CHAR name [200];
    } _f;
#pragma pack(pop)

    switch(panel_control) {
    case 0:
        close_panel(4);
        name_every_chassis();
        page_background = 0xff;
        load_team_logo();
        if (new_game_is_open == 1) {
            set_up_new_game();
            if (show_time_control_panel() == 1) {
                start_time_limit();
            }
            else {
                show_main_page();
            }
        }
        else {
            show_main_page();
        }
        new_game_is_open = 0;
        break;
    case 1:
        page_choice_1 = 0;
        close_panel(4);
        show_customise_drivers_panel();
        break;
    case 2:
        close_panel(4);
        show_swap_drivers_panel();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        close_panel(4);
        save_or_load(1, s_gptmp__tm_00717048);
        show_customise_engine_panel(panel_control - 2);
        break;
    case 8:
        close_panel(4);
        show_winning_points_panel();
        break;
    case 9:
        if (save_or_load(0x10, &DAT_00717054) == 0) {
            LoadStringA(app_instance, 0x3b86, &text_buffer, 0xff);
            _f.text1 = &text_buffer;
            show_message(main_window, _f.text1, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 10:
        if (save_or_load(2, &DAT_00717058) == 0) {
            LoadStringA(app_instance, 0x2409, &text_buffer, 0xff);
            _f.text2 = &text_buffer;
            show_message(main_window, _f.text2, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 0xb:
        GetPrivateProfileStringA
            (s_GPM_PATHS_00717080, &DAT_00717078, s_c__mps_gpm2_0071706c, _f.name, 200,
            s_GPM2MICP_INI_0071705c);
        strcat(_f.name, s__defaults_gcf_0071708c);
        if (save_or_load(0x10, _f.name) == 0) {
            LoadStringA(app_instance, 0x3bad, &text_buffer, 0xff);
            _f.text3 = &text_buffer;
            show_message(main_window, _f.text3, s_Grand_Prix_Manager_2_00715030, 0);
        }
        break;
    case 0xc:
        close_panel(4);
        return_to_teams_panel();
        break;
    case 0xd:
        show_race_calendar_page();
        break;
    }
}
