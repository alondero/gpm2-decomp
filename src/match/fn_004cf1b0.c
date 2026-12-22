// MATCH: exact
// Oracle function at virtual address 0x004cf1b0.

extern int active_control;
extern short DAT_00645d02;
void FUN_004e4e90();

void FUN_004cf1b0()
{
    if (active_control != 1) {
    } else {
        DAT_00645d02 = 0xb;
        FUN_004e4e90();
    }
}
