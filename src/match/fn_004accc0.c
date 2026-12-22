// MATCH: exact
// Oracle function at virtual address 0x004accc0.

typedef int code();

extern short DAT_0061b262;
extern short race_team;
extern unsigned int DAT_00651108;
extern short race_view_on;
extern unsigned char session_type;
extern short two_cars_view_on;
extern short race_seat;
extern int control_pictures;
extern int page_button_pictures;
extern char team_bar_shown;
extern unsigned int DAT_00718758;
extern int DAT_0071875c;
extern char s_dumgame_pcx_00719040[];
extern char s_dumgame_pcx_0071904c[];
extern char s_dumgame_pcx_00719058[];
extern char s_dumgame_pcx_00719064[];
extern char s_dumgame_pcx_00719088[];
extern char s_dumgame_pcx_00719094[];
extern char s_dumrace_pcx_00719070[];
extern char s_dumrace_pcx_0071907c[];
int no_key_action();
int show_main_page(void);
int palette_is_black(void);
int load_backdrop(char *param_1, int param_2);
int FUN_0042bf40();
int FUN_0042cbf0();
int open_race_page(void);
int FUN_004815c0(int param_1);
int FUN_00489800(void);
int fade_to_black(code *param_1);
int FUN_004a3cf0(void);
int free_race_cars(void);
int show_qualifying_times_page(int param_1);
int show_failed_to_qualify_page();
int FUN_004ab0e0(void);
int close_windows(void);
int FUN_0050b0c0();
int show_start_lights_page(void);
int FUN_0050bd90();
int FUN_005131c0(int player, int a, int b);
int FUN_00518b90();
int FUN_00523130();
int FUN_00523150(void);
int open_two_cars_page();

void FUN_004accc0(void)
{
    if (session_type != 0) {
        fade_to_black((void *)no_key_action);
        control_pictures = page_button_pictures;
        FUN_00518b90();
        FUN_00489800();
        FUN_004815c0(1);
        DAT_00651108 = 0;
        FUN_0050bd90();
        switch(DAT_0061b262) {
        case 1:
            show_start_lights_page();
            break;
        case 3:
            race_view_on = 1;
            DAT_00718758 = 1;
            DAT_0071875c = 1;
            FUN_005131c0((int)race_team, (int)race_seat, 1);
            load_backdrop(s_dumgame_pcx_00719040, 0x104);
            break;
        case 5:
            show_qualifying_times_page(0);
            FUN_004ab0e0();
            load_backdrop(s_dumgame_pcx_0071904c, 0x104);
            break;
        case 6:
            show_failed_to_qualify_page();
            load_backdrop(s_dumgame_pcx_00719058, 0x104);
            break;
        case 4:
            FUN_0050b0c0();
            load_backdrop(s_dumgame_pcx_00719064, 0x104);
            break;
        case 2:
            if (two_cars_view_on != 0) {
                open_two_cars_page();
                load_backdrop(s_dumrace_pcx_00719070, 0x104);
            }
            else {
                open_race_page();
                load_backdrop(s_dumrace_pcx_0071907c, 0x104);
            }
            break;
        case 7:
            open_two_cars_page();
            load_backdrop(s_dumgame_pcx_00719088, 0x104);
            break;
        }
        (*(unsigned char *)((char *)&team_bar_shown + 0)) = 0;
        FUN_00523150();
    }
    else {
        close_windows();
        free_race_cars();
        FUN_004a3cf0();
        FUN_00523130();
        if (palette_is_black() != 0) {
            fade_to_black((void *)no_key_action);
        }
        FUN_0042cbf0();
        FUN_0042bf40();
        show_main_page();
        load_backdrop(s_dumgame_pcx_00719094, 0x104);
    }
}
