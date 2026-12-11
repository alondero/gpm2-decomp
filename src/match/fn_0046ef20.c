// MATCH: exact
// Oracle function at virtual address 0x0046ef20. Workflow: docs/MATCHING.md

extern char DAT_0069f977[];

void FUN_0046ef20(int param_1, char param_2)
{
    DAT_0069f977[param_1 * 3704] = param_2;
}
