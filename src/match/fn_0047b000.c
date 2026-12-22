// MATCH: exact
// Oracle function at virtual address 0x0047b000.

extern int panel_control;
void close_panel();
void FUN_0047bb50();

void FUN_0047b000()
{
    if (panel_control != 0) {
        close_panel(4);
        FUN_0047bb50();
    } else {
        close_panel(0);
    }
}
