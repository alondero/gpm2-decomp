// MATCH: exact
extern int active_control;
void FUN_004a3cf0();
void FUN_004a3d20();
void show_main_page();

void FUN_00520420()
{
    if (active_control != 0) {
        FUN_004a3cf0();
        FUN_004a3d20();
        show_main_page();
    }
}
