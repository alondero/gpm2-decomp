// MATCH: exact
// Oracle function at virtual address 0x005093a0.

void FUN_00509370(char);

void FUN_005093a0(unsigned int param_1, char *param_2)
{
    int i;

    for (i = 0; i < param_1; i = i + 1) {
        FUN_00509370(*param_2);
        param_2 = param_2 + 1;
    }
}
