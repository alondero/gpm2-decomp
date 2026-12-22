// MATCH: exact
// Oracle function at virtual address 0x00494090.

extern int panel_control;
void FUN_00406e20();
void FUN_00509e50();

void FUN_00494090()
{
    switch (panel_control) {
    case 0:
        FUN_00406e20(0);
        FUN_00509e50(0x7f02);
        break;
    }
}
