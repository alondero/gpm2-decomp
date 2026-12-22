// MATCH: exact
// Oracle function at virtual address 0x004f69f0.

#include "window.h"

extern short focus_car;
extern int current_window;
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004a0c50(int param_1);
int FUN_004a1450(void);
int find_window(int param_1);
int push_window(int param_1);
int pop_window(void);

void FUN_004f69f0(void)
{
    int pp;
    int mm;

    pp = find_window(3);
    mm = 1;
    if (pp != -1) {
        if (push_window(pp) == -1) {
            mm = 0;
        }
        if ((windows[current_window].in_use != 0) &&
            (windows[current_window].handle != 0)) {
            FUN_004a1450();
            fill_area(0x1a, 0x22, 0x108, 0x8a, 10);
            FUN_004a0c50((int)focus_car);
        }
        if (mm != 0) {
            pop_window();
        }
    }
}
