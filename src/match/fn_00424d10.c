// MATCH: exact
// Oracle function at virtual address 0x00424d10.

extern short page_context;
extern int DAT_006b7420;
int close_panel(unsigned char param_1);
int load_team_drivers_page(void);
int show_staff_page(void);
int next_event(void);

void letter_page_action(void)
{
    close_panel(4);
    if (page_context == 10) {
        next_event();
    }
    else {
        switch (DAT_006b7420) {
        case 8:
            load_team_drivers_page();
            break;
        default:
            show_staff_page();
            break;
        }
    }
}
