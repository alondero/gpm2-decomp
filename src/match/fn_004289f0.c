// MATCH: exact
// Oracle function at virtual address 0x004289f0.

extern int panel_control;
void close_panel();
void FUN_00429910();

void FUN_004289f0()
{
    if (panel_control == 0) {
        close_panel(4);
        FUN_00429910();
    } else if (panel_control == 1) {
        close_panel(0);
    }
}
