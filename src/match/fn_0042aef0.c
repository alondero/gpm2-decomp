// MATCH: exact
// Oracle function at virtual address 0x0042aef0. Workflow: docs/MATCHING.md

extern char DAT_0069eee4[];

int FUN_0042aef0(int param_1, int param_2)
{
    return (int)&DAT_0069eee4[param_1 * 3704 + (param_2 + 4) * 52];
}
