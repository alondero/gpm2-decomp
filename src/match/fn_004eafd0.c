// MATCH: exact
// Oracle function at virtual address 0x004eafd0.

extern short page_context;
extern int active_control;
int stop_page_timer(void);
int next_event(void);
int FUN_004e8400(void);

void results_roll_page_action(void)
{
    if (active_control != 0) {
        stop_page_timer();
        switch ((int)page_context) {
        case 0:
            FUN_004e8400();
            break;
        case 10:
            next_event();
            break;
        }
    }
}
