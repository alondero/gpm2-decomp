// MATCH: exact
// Oracle function at virtual address 0x0050cbb0. Workflow: docs/MATCHING.md

extern int DAT_00638ba8;
int rand();

void FUN_0050cbb0(int param_1)
{
    int pp;

    pp = DAT_00638ba8 + param_1 * 1542 + *(unsigned char *)(DAT_00638ba8 + param_1 * 1542 + 0x511) * 3 + 0x517;
    *(char *)(pp + 1) = 3;
    *(char *)(pp + 2) = rand() * 10 / 0x7fff + 0x23;
}
