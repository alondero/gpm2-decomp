// MATCH: exact
// Oracle function at virtual address 0x004079d0.

extern int DAT_00713d38;
extern int DAT_00713d3c;
extern int timer_periods;
extern int timer_is_held;

void run_page_timer(int param_1)
{
    int mode;

    if ((param_1 & 2) != 0) {
        mode = 2;
    }
    else {
        mode = 4;
    }
    param_1 &= ~2;
    if ((param_1 == 0) && (timer_periods != 0)) {
        ((void (*)(int))DAT_00713d38)(mode);
    }
    else if ((param_1 == 1) && (timer_is_held != 0)) {
        ((void (*)(int))DAT_00713d3c)(mode);
    }
}
