// MATCH: exact
// Oracle function at virtual address 0x004df680.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern short page_context;
extern int page_choice_1;
extern short race_index;
extern unsigned char season_number;
extern int active_control;
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int next_event(void);
int leave_office_pages(void);
int show_achievement_graph_page(void);
int leave_results_pages(void);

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
            leave_office_pages();
        }
        else {
            leave_results_pages();
        }
        break;
    case 2:
        show_achievement_graph_page();
        break;
    case 3:
        page_choice_1 = page_choice_1 + 1;
        if ((int)local_8 <= page_choice_1) {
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
