// MATCH: exact
// Oracle function at virtual address 0x0043be10. Workflow: docs/MATCHING.md

extern short DAT_00716256;
void FUN_0044ead0();

void FUN_0043be10(char param_1)
{
    if (param_1 != -1) {
        DAT_00716256 = param_1;
    }
    FUN_0044ead0(0);
}
