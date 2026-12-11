// MATCH: exact
// Oracle function at virtual address 0x00405af0. Workflow: docs/MATCHING.md

extern char DAT_006e8ef0;
void FUN_0044ead0();

void FUN_00405af0(int param_1)
{
    int aa;

    aa = DAT_006e8ef0;
    DAT_006e8ef0 = 0xb;
    FUN_0044ead0(param_1);
    DAT_006e8ef0 = aa;
}
