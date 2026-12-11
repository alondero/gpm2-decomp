// MATCH: exact
// Oracle function at virtual address 0x00408b00. Workflow: docs/MATCHING.md

extern int DAT_006dfb08;
extern int DAT_006e5714;
extern int DAT_006e5718;
extern char DAT_006dd4f8;
void FUN_00408b40(char, char);

void FUN_00408b00(int param_1, int param_2, int param_3, char param_4)
{
    DAT_006dfb08 = param_1;
    DAT_006e5714 = param_2;
    DAT_006e5718 = param_3;
    FUN_00408b40(DAT_006dd4f8, param_4);
}
