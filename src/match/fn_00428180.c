// MATCH: exact
// Oracle function at virtual address 0x00428180.

extern int panel_control;
void FUN_00406e20();
void FUN_0041d550();

void FUN_00428180()
{
    FUN_00406e20(0);
    if (panel_control == 0) {
        FUN_0041d550(1);
    } else {
        FUN_0041d550(0);
    }
}
