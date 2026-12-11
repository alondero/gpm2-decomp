// MATCH: exact
// Oracle function at virtual address 0x004032e0. Workflow: docs/MATCHING.md

extern char DAT_006dadf0[];
int FUN_00403340();
int strcpy();
int strcat();

void FUN_004032e0(char *param_1, int param_2, int param_3)
{
    char local[260];

    strcpy(local, DAT_006dadf0);
    strcat(local, param_1);
    FUN_00403340(local, param_2, param_3);
    return;
}
