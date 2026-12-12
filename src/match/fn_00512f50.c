// MATCH: exact
// Oracle function at virtual address 0x00512f50. Workflow: docs/MATCHING.md

extern char DAT_00646080[];
extern short DAT_0067dbd4;
int strcpy();
void FUN_00512530();

void FUN_00512f50(char *param_1)
{
    int pp;

    for (pp = 0; pp < 9; pp++) {
        strcpy(&DAT_00646080[pp * 151],&DAT_00646080[(pp + 1) * 151]);
    }
    strcpy(DAT_00646080 + 0x54f,param_1);
    DAT_0067dbd4 = 9;
    FUN_00512530(0,DAT_0067dbd4);
}
