// MATCH: exact
// Oracle function at virtual address 0x00410830. Workflow: docs/MATCHING.md

extern int DAT_00717610;
extern short DAT_00645d02;
void FUN_004c3df0();
void FUN_004cf1e0();

void FUN_00410830()
{
    if (DAT_00717610 != 0) {
        if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        } else {
            FUN_004cf1e0();
        }
    }
}
