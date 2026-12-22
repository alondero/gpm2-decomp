// MATCH: exact
// Oracle function at virtual address 0x004accc0.

typedef int code();

extern short DAT_0061b262;
extern short race_team;
extern unsigned int DAT_00651108;
extern short DAT_0066d40a;
extern unsigned char session_type;
extern short DAT_0067d9d6;
extern short DAT_0067db2c;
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
int FUN_00480420(void);
int FUN_004815c0(int param_1);
int FUN_00489800(void);
int fade_to_black(code *param_1);
int FUN_004a3cf0(void);
int FUN_004a3d20(void);
int FUN_004a8f30(int param_1);
int FUN_004aa1c0();
int FUN_004ab0e0(void);
int FUN_004f4b30(void);
int FUN_0050b0c0();
int FUN_0050b100(void);
int FUN_0050bd90();
int FUN_005131c0(int player, int a, int b);
int FUN_00518b90();
int FUN_00523130();
int FUN_00523150(void);
int FUN_0052bcb0();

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
            FUN_0050b100();
            break;
        case 3:
            DAT_0066d40a = 1;
            DAT_00718758 = 1;
            DAT_0071875c = 1;
            FUN_005131c0((int)race_team, (int)DAT_0067db2c, 1);
            load_backdrop(s_dumgame_pcx_00719040, 0x104);
            break;
        case 5:
            FUN_004a8f30(0);
            FUN_004ab0e0();
            load_backdrop(s_dumgame_pcx_0071904c, 0x104);
            break;
        case 6:
            FUN_004aa1c0();
            load_backdrop(s_dumgame_pcx_00719058, 0x104);
            break;
        case 4:
            FUN_0050b0c0();
            load_backdrop(s_dumgame_pcx_00719064, 0x104);
            break;
        case 2:
            if (DAT_0067d9d6 != 0) {
                FUN_0052bcb0();
                load_backdrop(s_dumrace_pcx_00719070, 0x104);
            }
            else {
                FUN_00480420();
                load_backdrop(s_dumrace_pcx_0071907c, 0x104);
            }
            break;
        case 7:
            FUN_0052bcb0();
            load_backdrop(s_dumgame_pcx_00719088, 0x104);
            break;
        }
        (*(unsigned char *)((char *)&team_bar_shown + 0)) = 0;
        FUN_00523150();
    }
    else {
        FUN_004f4b30();
        FUN_004a3d20();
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
