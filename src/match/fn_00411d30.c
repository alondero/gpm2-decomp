// MATCH: exact
// Oracle function at virtual address 0x00411d30. Workflow: docs/MATCHING.md

extern char DAT_006dadf0[];
int FUN_00411d80();
int strcpy();
int strcat();

void FUN_00411d30(int param_1, int param_2)
{
    char aa[260];

    strcpy(aa, DAT_006dadf0);
    strcat(aa, param_1);
    FUN_00411d80(param_1, param_2);
    return;
}
