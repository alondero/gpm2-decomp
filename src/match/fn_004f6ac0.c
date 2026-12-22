// MATCH: exact
// Oracle function at virtual address 0x004f6ac0.

#include "window.h"

extern int DAT_005b01f8;
extern short focus_car;
extern int current_window;
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004a1450(void);
int find_window(int param_1);
int FUN_004f6ce0(void);
int FUN_004f7070(int param_1, int param_2);
int push_window(int param_1);
int pop_window(void);

void FUN_004f6ac0(void)
{
    int pp;
    int mm;

    pp = find_window(7);
    mm = 1;
    if (pp != -1) {
        if (push_window(pp) == -1) {
            mm = 0;
        }
        if ((windows[current_window].in_use != 0) &&
            (windows[current_window].handle != 0)) {
            FUN_004a1450();
            fill_area(0x1a, 0x22, 0x108, 0x8a, 10);
            DAT_005b01f8 = 0;
            FUN_004f6ce0();
            FUN_004f7070((int)focus_car, 0xe0, 0);
        }
        if (mm != 0) {
            pop_window();
        }
    }
}
