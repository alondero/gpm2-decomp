// MATCH: exact
// Oracle function at virtual address 0x004df680.

extern short page_context;
extern int page_choice_1;
extern short race_index;
extern unsigned char season_number;
extern int active_control;
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int undim_control(int param_1, int param_2);
int next_event(void);
int FUN_004d71a0(void);
int show_achievement_graph_page(void);
int FUN_004e8400(void);

void achievement_page_action(void)
{
    unsigned int local_8;

    local_8 = season_number - 1;
    if ((race_index == 0) && (page_context == 10)) {
        local_8 = local_8 + 1;
    }
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else if (page_context == 0) {
            FUN_004d71a0();
        }
        else {
            FUN_004e8400();
        }
        break;
    case 2:
        show_achievement_graph_page();
        break;
    case 3:
        page_choice_1 = page_choice_1 + 1;
        if ((int)local_8 <= page_choice_1 + 0) {
            dim_control(3, 0);
        }
        undim_control(4, 0);
        show_page(0);
        break;
    case 4:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            dim_control(4, 0);
        }
        undim_control(3, 0);
        show_page(0);
        break;
    }
}
