// MATCH: exact
// Oracle function at virtual address 0x004cf1b0. Workflow: docs/MATCHING.md

extern int DAT_00717610;
extern short DAT_00645d02;
void FUN_004e4e90();

void FUN_004cf1b0()
{
    if (DAT_00717610 != 1) {
    } else {
        DAT_00645d02 = 0xb;
        FUN_004e4e90();
    }
}
