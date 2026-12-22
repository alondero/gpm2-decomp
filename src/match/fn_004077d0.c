// MATCH: exact
// Oracle function at virtual address 0x004077d0.

extern unsigned int page_timer_call;
extern unsigned int timer_periods;
int restart_timer(int slot);

void start_timer(unsigned int callback, int rate, int slot)
{
    (&page_timer_call)[slot] = callback;
    (&timer_periods)[slot] = 1000 / rate;
    restart_timer(slot);
}
