// MATCH: exact
// Oracle function at virtual address 0x00521710. Workflow: docs/MATCHING.md

extern int DAT_00717610;
void FUN_004e8650();

void FUN_00521710()
{
    if (DAT_00717610 != 0) {
        FUN_004e8650();
    }
}
