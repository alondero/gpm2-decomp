// MATCH: exact
// Oracle function at virtual address 0x00464e40.

unsigned int FUN_00464eb0(int param_1, int param_2);

unsigned int FUN_00464e40(unsigned int param_1)
{
    if ((FUN_00464eb0(param_1, 0)) && (FUN_00464eb0(param_1, 1)) && (FUN_00464eb0(param_1, 2))) {
        return 1;
    }
    else {
        return 0;
    }
}
