// MATCH: exact
// Oracle function at virtual address 0x004aa140.

extern short DAT_006b1cb2;
extern short qualifying_count;
int show_failed_to_qualify_page(void);
int show_start_lights_page(void);
int choose_race_drivers(void);

void leave_qualifying_times(void)
{
    int bVar1;
    int i;

    bVar1 = 0;
    for (i = 0; i < qualifying_count; i++) {
        if ((&DAT_006b1cb2)[i * 0xd] == 2) {
            bVar1 = 1;
        }
    }
    if (bVar1) {
        show_failed_to_qualify_page();
    }
    else {
        show_start_lights_page();
        choose_race_drivers();
    }
}
