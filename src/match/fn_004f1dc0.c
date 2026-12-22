// MATCH: exact
// Oracle function at virtual address 0x004f1dc0.

unsigned int FUN_004f1d00(unsigned int param_1, int param_2, unsigned int param_3);
unsigned int FUN_004f1d60(unsigned int param_1, int param_2, unsigned int param_3);

unsigned int FUN_004f1dc0(unsigned int param_1, int param_2, unsigned int param_3)
{
    if (param_2 >= 0) {
        param_1 = FUN_004f1d00(param_1, param_2, param_3);
    }
    else {
        param_1 = FUN_004f1d60(param_1, -param_2, param_3);
    }
    return param_1;
}
