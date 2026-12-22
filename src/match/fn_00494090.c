// MATCH: exact
// Oracle function at virtual address 0x00494090.

extern int panel_control;
void close_panel();
void set_cursor();

void FUN_00494090()
{
    switch (panel_control) {
    case 0:
        close_panel(0);
        set_cursor(0x7f02);
        break;
    }
}
