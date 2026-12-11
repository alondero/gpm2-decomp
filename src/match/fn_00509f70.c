// MATCH: exact
// Oracle function at virtual address 0x00509f70. Workflow: docs/MATCHING.md

extern int DAT_0071b9ec;
void FUN_00507e90();
void FUN_00509e50();

void FUN_00509f70()
{
    if (DAT_0071b9ec != 0) {
        FUN_00507e90();
    }
    FUN_00509e50(0x7f00);
}
