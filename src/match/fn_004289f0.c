// MATCH: exact
// Oracle function at virtual address 0x004289f0.

extern int panel_control;
void FUN_00406e20();
void FUN_00429910();

void FUN_004289f0()
{
    if (panel_control == 0) {
        FUN_00406e20(4);
        FUN_00429910();
    } else if (panel_control == 1) {
        FUN_00406e20(0);
    }
}
