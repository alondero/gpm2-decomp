// MATCH: exact
// Oracle function at virtual address 0x0043d670. Workflow: docs/MATCHING.md

extern short DAT_00716250;
void FUN_0043d790();
void FUN_0043cf50();

void FUN_0043d670(char param_1)
{
    if (param_1 != -1) {
        DAT_00716250 = param_1;
        FUN_0043d790();
    }
    FUN_0043cf50();
}
