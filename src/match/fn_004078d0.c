// MATCH: exact
// Oracle function at virtual address 0x004078d0.

extern unsigned int timer_periods;
extern unsigned int timer_is_held;
extern unsigned int _DAT_00715060;
int restart_timer(int slot);

void restart_timers(void)
{
    if (timer_is_held != 0) {
        restart_timer(1);
    }
    else {
        if (timer_periods != 0) {
            restart_timer(0);
        }
        else {
            _DAT_00715060 = 0;
        }
    }
}
