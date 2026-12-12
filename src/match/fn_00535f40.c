// MATCH: exact
// Oracle function at virtual address 0x00535f40. Workflow: docs/MATCHING.md

extern char DAT_0054ccb0[];
int strcmp();

int FUN_00535f40(char *param_1)
{
    int pp;

    for (pp = 0; pp < 4; pp++) {
        if (strcmp(param_1,&DAT_0054ccb0[pp * 70]) == 0) {
            break;
        }
    }
    return pp;
}
