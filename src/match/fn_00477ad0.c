// MATCH: exact
// Oracle function at virtual address 0x00477ad0.

int strcpy();
int strlen();

char * FUN_00477ad0(char *param_1, char *param_2)
{
    int local_8;

    local_8 = strlen(param_1) - 1;
    strcpy(param_2, param_1);
    while (local_8 >= 0) {
        if (param_2[local_8] == ' ') {
            param_2[local_8] = 0;
            local_8 = local_8 - 1;
        }
        else {
            local_8 = -1;
        }
    }
    return param_2;
}
