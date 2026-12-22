// MATCH: exact
// Oracle function at virtual address 0x00518200.

extern unsigned char DAT_0071be94;
extern int network_mode;
extern unsigned char DAT_006510d0;
extern int DAT_005caf60;
void FUN_00507f90();
void FUN_00523390();
void FUN_005185a0();
void FUN_004f55b0();
void FUN_00520e30();
void activate_window();
void close_panel();
void FUN_00481230();
void FUN_004b3f60();
void FUN_0040fa50();
void load_backdrop();
void restore_screen();
void show_page();
void FUN_004810e0();
void resume_race_clock();
void set_cursor();

void FUN_00518200(void)
{
    if (DAT_0071be94 != 0) {
        return;
    }
    DAT_0071be94 = 1;
    if (network_mode != 0) {
        FUN_00507f90(0x1388);
    }
    DAT_0071be94 = 0;
    FUN_00523390();
    FUN_005185a0();
    FUN_004f55b0();
    FUN_00520e30();
    activate_window(0);
    if (DAT_006510d0 == 0x14) {
        close_panel(0);
        FUN_00481230(1);
    } else if (DAT_006510d0 >= 1 && DAT_006510d0 <= 0xa) {
        FUN_004b3f60();
        FUN_0040fa50(1);
        load_backdrop("dumrace.pcx", 0x104);
        close_panel(4);
        restore_screen();
        DAT_005caf60 = 0;
        show_page(0);
        FUN_004810e0();
    }
    FUN_004f55b0();
    resume_race_clock();
    set_cursor(0x7f00);
}
