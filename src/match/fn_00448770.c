// MATCH: exact
// Oracle function at virtual address 0x00448770.

typedef int code();

extern unsigned char DAT_00647457;
extern unsigned int DAT_00697434;
extern unsigned char DAT_00715080;
extern char s_dumgame_pcx_00717350[];
int close_panel(unsigned char param_1);
int no_key_action(void);
int show_main_page(void);
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_0042bf40(void);
int start_time_limit(void);
int update_race_panel(unsigned int param_1, unsigned int param_2);
int resume_race_clock(void);
int fade_to_black(code *param_1);

void team_to_play_panel_action(void)
{
    if (DAT_00697434 == 1) {
        close_panel(0);
        resume_race_clock();
        DAT_00647457 = 0;
        update_race_panel(0xffff, 1);
    }
    else {
        if (DAT_00697434 == 3) {
            fade_to_black(no_key_action);
            load_backdrop(s_dumgame_pcx_00717350, 0x104);
            FUN_0042bf40();
        }
        close_panel(4);
        DAT_00715080 = 0xff;
        show_main_page();
        start_time_limit();
    }
}
