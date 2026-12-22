// MATCH: exact
// Oracle function at virtual address 0x005094c0.

extern int baton_hold_ticks;
extern int baton_wait_ticks;

void set_baton_times(int param_1, int param_2)
{
    baton_hold_ticks = param_1 / 10;
    baton_wait_ticks = param_2 / 10;
}
