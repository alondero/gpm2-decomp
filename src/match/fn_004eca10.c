// MATCH: exact
// Oracle function at virtual address 0x004eca10.

extern unsigned int active_control;
int stop_page_timer(void);
int next_event(void);

void teams_roll_page_action(void)
{
    if (active_control != 0) {
        stop_page_timer();
        next_event();
    }
}
