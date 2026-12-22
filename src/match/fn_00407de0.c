// MATCH: exact
// Oracle function at virtual address 0x00407de0.

int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);

void FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, int param_7)
{
    if ((param_7 & 1) != 0) {
        FUN_00405530(param_1, param_2, param_3, param_2, param_5);
        FUN_00405530(param_3, param_2, param_3, param_4 + 1, param_6);
        FUN_00405530(param_3, param_4, param_1, param_4, param_6);
        FUN_00405530(param_1, param_4, param_1, param_2, param_5);
    }
    else {
        FUN_00405530(param_1, param_2, param_3, param_2, param_6);
        FUN_00405530(param_3, param_2, param_3, param_4 + 1, param_5);
        FUN_00405530(param_3, param_4, param_1, param_4, param_5);
        FUN_00405530(param_1, param_4, param_1, param_2, param_6);
    }
}
