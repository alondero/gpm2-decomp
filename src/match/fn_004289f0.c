// MATCH: exact
// Oracle function at virtual address 0x004289f0. Workflow: docs/MATCHING.md

extern int DAT_00715090;
void FUN_00406e20();
void FUN_00429910();

void FUN_004289f0()
{
    if (DAT_00715090 == 0) {
        FUN_00406e20(4);
        FUN_00429910();
    } else if (DAT_00715090 == 1) {
        FUN_00406e20(0);
    }
}
