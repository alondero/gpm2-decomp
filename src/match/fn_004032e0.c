// MATCH: exact
// Oracle function at virtual address 0x004032e0.

extern char DAT_006dadf0[];
int load_file();
int strcpy();
int strcat();

void FUN_004032e0(char *param_1, int param_2, int param_3)
{
    char local[260];

    strcpy(local, DAT_006dadf0);
    strcat(local, param_1);
    load_file(local, param_2, param_3);
    return;
}
