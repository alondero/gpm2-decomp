// MATCH: exact
// Oracle function at virtual address 0x004aa140.

extern short DAT_006b1cb2;
extern short qualifying_count;
int show_failed_to_qualify_page(void);
int show_start_lights_page(void);
int FUN_00526e60(void);

void FUN_004aa140(void)
{
    int bVar1;
    int local_c;

    bVar1 = 0;
    for (local_c = 0; local_c < qualifying_count; local_c++) {
        if ((&DAT_006b1cb2)[local_c * 0xd] == 2) {
            bVar1 = 1;
        }
    }
    if (bVar1) {
        show_failed_to_qualify_page();
    }
    else {
        show_start_lights_page();
        FUN_00526e60();
    }
}
