// MATCH: exact
// Oracle function at virtual address 0x0046eef0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0069f977[];

int FUN_0046eef0(int param_1)
{
    return DAT_0069f977[param_1 * 3704];
}
