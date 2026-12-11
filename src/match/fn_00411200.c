// MATCH: exact
// Oracle function at virtual address 0x00411200. Workflow: docs/MATCHING.md

extern char DAT_0069f3e0[];

int FUN_00411200(int param_1, int param_2, int param_3)
{
    *(short *)&DAT_0069f3e0[param_1 * 3704 + param_2 * 28] = param_3;
    return param_3;
}
