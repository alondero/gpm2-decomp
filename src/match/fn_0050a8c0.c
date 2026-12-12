// MATCH: exact
// Oracle function at virtual address 0x0050a8c0. Workflow: docs/MATCHING.md

extern int DAT_0054e140[];
extern int DAT_0054e6b8;
extern int DAT_0057b2e6[];

void FUN_0050a8c0(int param_1,int param_2)
{
    int pp;

    if (0) {
        if (DAT_0054e6b8 != 0) {
            if (DAT_0054e6b8 >= 0x32) {
                DAT_0054e6b8 = 0;
            }
            pp = (int)&DAT_0054e140[(DAT_0054e6b8 - 1) * 7];
            *(int *)pp = param_1;
            *(int *)(pp + 4) = *(int *)(pp + 4) + 1;
            *(int *)(pp + 8) = *(int *)(pp + 8) + 1;
            if (DAT_0057b2e6[0] == param_2) {
                *(int *)(pp + param_2 * 4 + 0xc) = 2;
            } else {
                *(int *)(pp + param_2 * 4 + 0xc) = 1;
            }
        }
    }
}
