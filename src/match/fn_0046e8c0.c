// MATCH: exact
// Oracle function at virtual address 0x0046e8c0.

unsigned int FUN_004ce400(unsigned int param_1, unsigned int param_2, int param_3);
unsigned int FUN_004ce4c0(int param_1);

unsigned int FUN_0046e8c0(unsigned int param_1, unsigned int param_2, int param_3)
{
    if (FUN_004ce4c0(param_3) == 0) {
        return 0;
    }
    if (param_3 == 0xf) {
        return FUN_004ce400(param_1, param_2, param_3);
    }
    return 1;
}
