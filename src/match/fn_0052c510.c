// MATCH: exact
// Oracle function at virtual address 0x0052c510.

#include "window.h"
#include "control.h"

extern int page_draw;
void draw_race_page();
int find_control();
int FUN_0052c4f0();
void draw_control();

void FUN_0052c510(int apply, unsigned int flags)
{
    struct {
        int slot;
        int pair;
    } s;

    if (page_draw == (int)draw_race_page) {
        s.slot = find_control(0x1f);
    } else {
        s.slot = find_control(0x25);
    }
    if (s.slot != -1) {
        s.pair = FUN_0052c4f0();
        page_controls[s.slot].pressed_picture = s.pair - 1;
        page_controls[s.slot].picture = s.pair;
        windows[0].controls[s.slot].pressed_picture = page_controls[s.slot].pressed_picture;
        windows[0].controls[s.slot].picture = page_controls[s.slot].picture;
        if (apply != 0) {
            draw_control(s.slot, flags < 1 ? 4 : 0);
        }
    }
}
