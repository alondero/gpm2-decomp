// MATCH: exact
// Oracle function at virtual address 0x0047b000.

extern int panel_control;
void FUN_00406e20();
void FUN_0047bb50();

void FUN_0047b000()
{
    if (panel_control != 0) {
        FUN_00406e20(4);
        FUN_0047bb50();
    } else {
        FUN_00406e20(0);
    }
}
