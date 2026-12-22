// MATCH: exact
// Oracle function at virtual address 0x004f1d00.

unsigned int FUN_004f1d00(unsigned int param_1, int param_2, unsigned int param_3)
{
    param_1 = (param_2 + 100) * param_1;
    param_1 = param_1 / 100;
    if ((1 < param_3) && ((param_1 / param_3) * param_3 != param_1)) {
        param_1 = (param_1 / param_3 + 1) * param_3;
    }
    return param_1;
}
