// MATCH: exact
// Oracle function at virtual address 0x004816c0. Workflow: docs/MATCHING.md

extern char DAT_006510e0[];
extern unsigned char DAT_0067dbcc;

void FUN_004816c0(char param_1)
{
    DAT_006510e0[DAT_0067dbcc] = param_1;
    DAT_0067dbcc++;
}
