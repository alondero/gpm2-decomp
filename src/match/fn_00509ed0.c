// MATCH: exact
// Oracle function at virtual address 0x00509ed0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
void FUN_00509f00();

void FUN_00509ed0()
{
    if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
        FUN_00509f00();
    }
}
