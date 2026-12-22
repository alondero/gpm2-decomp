// MATCH: exact
// Oracle function at virtual address 0x0047c640.

extern int panel_control;
void close_panel();
void FUN_0047a9f0();

void FUN_0047c640()
{
    if (panel_control != 0) {
        close_panel(4);
        FUN_0047a9f0();
    } else {
        close_panel(0);
    }
}
