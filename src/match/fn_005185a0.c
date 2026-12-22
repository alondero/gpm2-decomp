// MATCH: exact
// Oracle function at virtual address 0x005185a0.

extern int DAT_00651108;
extern int DAT_0066d1a8;
int draw_race_buttons();

void FUN_005185a0()
{
    if (DAT_0066d1a8 != 0) {
        draw_race_buttons(0, 1);
    }
    DAT_00651108 = 0;
    DAT_0066d1a8 = 0;
}
