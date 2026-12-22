// MATCH: exact
// Oracle function at virtual address 0x004e77e0.

int memcpy();

int FUN_004e77e0(int param_1, void *param_2)
{
    if (*(short *)(param_1 + 0x3660) >= 0x3a) {
        return 0;
    }
    else {
        memcpy((void *)(*(short *)(param_1 + 0x3660) * 0xf0 + param_1), param_2, 0xf0);
        (*(short *)(param_1 + 0x3660))++;
    }
    return 1;
}
