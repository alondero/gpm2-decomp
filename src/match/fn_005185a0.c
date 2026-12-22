// MATCH: exact
// Oracle function at virtual address 0x005185a0.

extern int race_buttons_held;
extern int DAT_0066d1a8;
int draw_race_buttons();

void release_race_buttons()
{
    if (DAT_0066d1a8 != 0) {
        draw_race_buttons(0, 1);
    }
    race_buttons_held = 0;
    DAT_0066d1a8 = 0;
}
