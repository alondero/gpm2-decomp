// MATCH: exact
// Oracle function at virtual address 0x00477ea0.

extern int page_choice_1;
extern int common_button_pictures;
extern int control_pictures;
extern short player_team;
extern char DAT_00717e88;
extern char DAT_00717e8c;
extern char DAT_00717e90;
extern char DAT_00717e94;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_research_projects_page(void);
int research_projects_page_action(void);

void show_research_projects_page(void)
{
    int local_c;
    int local_8;

    local_8 = 0x69;
    control_pictures = common_button_pictures;
    page_choice_1 = (int)player_team;
    open_page(draw_research_projects_page, research_projects_page_action, ignore_key);
    add_control(0, &DAT_00717e88, 0x23a, 0x199, 2, 0x400d, 0, 0xb, 0);
    add_control(0x3c, &DAT_00717e8c, 0x11b, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    add_control(0x3c, &DAT_00717e90, 0x193, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    add_control(0x3c, &DAT_00717e94, 0x20b, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    for (local_c = 0; local_c < 9; local_c = local_c + 1) {
        add_control(0, (&PTR_s_Active_Suspension_0071e6f8)[local_c], 0x28, local_8, 4, local_c + 0x31, 0, 0, 0)
            ;
        local_8 = local_8 + 0x20;
    }
    add_icon_bar();
    show_page(0);
}
