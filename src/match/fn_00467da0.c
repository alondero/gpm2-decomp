// MATCH: exact
// Oracle function at virtual address 0x00467da0. Workflow: docs/MATCHING.md

extern unsigned char DAT_00681190;
void FUN_00465780();

void FUN_00467da0()
{
    if (DAT_00681190 == 1) {
        FUN_00465780(4);
    } else {
        FUN_00465780(3);
    }
}
