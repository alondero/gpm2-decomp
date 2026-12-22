// MATCH: exact
// Oracle function at virtual address 0x004a8f00.

extern short DAT_00651b48;
int FUN_004ab0e0();
int activate_window();

void FUN_004a8f00()
{
    activate_window(0);
    FUN_004ab0e0();
    DAT_00651b48 = 1;
}
