// MATCH: exact
// Oracle function at virtual address 0x00407810.

extern int second_timer_call;
extern int timer_is_held;
int restart_timer();

void restart_second_timer_held(int a1, int held)
{
    second_timer_call = a1;
    timer_is_held = held;
    restart_timer(1);
}
