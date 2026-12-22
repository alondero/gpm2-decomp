// MATCH: exact
// Oracle function at virtual address 0x004077d0.

extern unsigned int DAT_00713d38;
extern unsigned int timer_periods;
int restart_timer(int slot);

void start_timer(unsigned int callback, int rate, int slot)
{
    (&DAT_00713d38)[slot] = callback;
    (&timer_periods)[slot] = 1000 / rate;
    restart_timer(slot);
}
