// MATCH: exact
// Oracle function at virtual address 0x00518580.

extern int race_buttons_held;
extern int DAT_0066d1a8;

void hold_race_buttons()
{
    race_buttons_held = 1;
    DAT_0066d1a8 = 0;
}
