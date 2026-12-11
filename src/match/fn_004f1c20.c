// MATCH: exact
// Oracle function at virtual address 0x004f1c20. Workflow: docs/MATCHING.md

int FUN_004f0df0(char);

int FUN_004f1c20(char param_1)
{
    int aa;

    aa = FUN_004f0df0(param_1);
    return (4 - aa) * 2 + 0x10;
}
