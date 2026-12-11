// MATCH: exact
// Oracle function at virtual address 0x004f5890. Workflow: docs/MATCHING.md

int FUN_004f5810();
int FUN_004f58c0();

int FUN_004f5890(int param_1)
{
    return FUN_004f5810(FUN_004f58c0(param_1));
}
