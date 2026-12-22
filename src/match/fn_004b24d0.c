// MATCH: exact
// Oracle function at virtual address 0x004b24d0.

int FUN_004b24d0(int param_1, int param_2)
{
    int local_c;
    int local_8;

    local_8 = 0;
    if (*(short *)(param_2 + 0x2a) != *(short *)(param_1 + 0x2a)) {
        local_8 = local_8 + 0x19;
    }
    else {
        for (local_c = 0; local_c < *(short *)(param_2 + 0x2a); local_c = local_c + 1) {
            if (*(short *)(param_2 + 0x1c + local_c * 2) != *(short *)(param_1 + 0x1c + local_c * 2)) {
                local_8 = local_8 + 1;
            }
        }
    }
    if (*(short *)(param_2 + 0x16) != *(short *)(param_1 + 0x16)) {
        local_8 = local_8 + ((int)*(short *)(param_2 + 0x18) - (int)*(short *)(param_1 + 0x18));
    }
    if (*(short *)(param_2 + 0x18) != *(short *)(param_1 + 0x18)) {
        local_8 = local_8 + ((int)*(short *)(param_2 + 0x18) - (int)*(short *)(param_1 + 0x18));
    }
    if (*(short *)(param_2 + 0x2c) != *(short *)(param_1 + 0x2c)) {
        local_8 = local_8 + 5;
    }
    for (local_c = 0; local_c < 4; local_c = local_c + 1) {
        if (*(unsigned char *)(local_c + 0x89 + param_2) != *(unsigned char *)(local_c + 0x89 + param_1)) {
            local_8 = local_8 + 10;
        }
    }
    if (*(short *)(param_2 + 0x72) != *(short *)(param_1 + 0x72)) {
        local_8 = local_8 + 5;
    }
    if (*(short *)(param_2 + 0x76) != *(short *)(param_1 + 0x76)) {
        local_8 = local_8 + 5;
    }
    return local_8;
}
