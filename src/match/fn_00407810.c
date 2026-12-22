// MATCH: exact
// Oracle function at virtual address 0x00407810.

extern int DAT_00713d3c;
extern int timer_is_held;
int restart_timer();

void FUN_00407810(int a1, int a2)
{
    DAT_00713d3c = a1;
    timer_is_held = a2;
    restart_timer(1);
}
