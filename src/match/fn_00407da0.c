// MATCH: exact
// Oracle function at virtual address 0x00407da0.

int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);

void FUN_00407da0(unsigned int param_1, int param_2, unsigned int param_3, int param_4, unsigned int param_5)
{
    for (; param_2 <= (param_4 + 0); param_2 = param_2 + 1) {
        FUN_00405530(param_1, param_2, param_3, param_2, param_5);
    }
}
