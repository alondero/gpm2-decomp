// MATCH: exact
// Oracle function at virtual address 0x004c3a00.

unsigned int FUN_004c3a00(int param_1)
{
    if ((((param_1 == 2) || (param_1 == 0)) || (param_1 == 1)) ||
        (((param_1 == 5 || (param_1 == 6)) || (param_1 == 8)))) {
        return 1;
    }
    else {
        return 0;
    }
}
