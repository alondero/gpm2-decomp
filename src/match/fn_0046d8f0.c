// MATCH: exact
// Oracle function at virtual address 0x0046d8f0.

extern unsigned char session_type;
extern unsigned int page_draw;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int panel_control;
extern unsigned char DAT_007176e0;
int draw_panel_control(int param_1, unsigned char param_2);
int close_panel(unsigned char param_1);
int draw_externals_page(void);
int FUN_0046dd90(int param_1, int param_2, int param_3, int param_4);
int FUN_0046e0b0(int param_1, unsigned int param_2, int param_3, int param_4);
int FUN_0046e4c0(int param_1, unsigned int param_2, int param_3, int param_4);
int FUN_0046e920(int param_1, unsigned int param_2, int param_3, int param_4);
int set_controls_on(int param_1, int param_2, int param_3, int param_4);

void new_parts_panel_action(void)
{
    unsigned int local_c;
    unsigned int local_8;

    if (DAT_007176e0 != 0) {
        local_c = 0;
        local_8 = 0x13;
    }
    else {
        if (page_draw == draw_externals_page) {
            local_c = 0xb;
            local_8 = 0x13;
        }
        else {
            local_c = 0;
            local_8 = 0xb;
        }
    }
    switch(panel_control) {
    case 0:
        close_panel(0);
        break;
    case 1:
        FUN_0046dd90(page_choice_1, page_choice_2, local_c, local_8);
        break;
    case 2:
        FUN_0046e4c0(page_choice_1, page_choice_2, local_c, local_8);
        break;
    case 3:
        FUN_0046e920(page_choice_1, page_choice_2, local_c, local_8);
        break;
    case 4:
        FUN_0046e0b0(page_choice_1, page_choice_2, local_c, local_8);
        break;
    case 5:
        DAT_007176e0 = 1 - DAT_007176e0;
        if (session_type != 0) {
            set_controls_on(panel_control, panel_control, DAT_007176e0, 1);
        }
        else {
            set_controls_on(panel_control, panel_control, DAT_007176e0, 0);
        }
        draw_panel_control(panel_control, 0);
        break;
    }
}
