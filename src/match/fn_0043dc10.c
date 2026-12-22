// MATCH: exact
// Oracle function at virtual address 0x0043dc10.

int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);

void FUN_0043dc10(int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    param_3 = param_3 - 1;
    param_4 = param_4 - 1;
    FUN_00405530(param_1, param_2, param_3 + param_1, param_2, param_5);
    FUN_00405530(param_1, param_2, param_1, param_4 * 1 + param_2, param_5);
    FUN_00405530(param_3 + param_1, param_4 * 1 + param_2, param_1, param_4 * 1 + param_2, param_5);
    FUN_00405530(param_3 + param_1, param_4 * 1 + param_2, param_3 + param_1, param_2, param_5);
}
