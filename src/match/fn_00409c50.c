// MATCH: exact
// Oracle function at virtual address 0x00409c50.

char FUN_00403630(unsigned int param_1, int param_2, unsigned int param_3, int param_4);

unsigned int FUN_00409c50(void)
{
    int local_8;

    if (FUN_00403630(10, 0, 0x2f, 0x13) == 1) {
        local_8 = 1;
    }
    else {
        if (FUN_00403630(0x32, 0, 100, 0x13) == 1) {
            local_8 = 2;
        }
        else {
            if (FUN_00403630(0x73, 0, 0xbe, 0x13) == 1) {
                local_8 = 3;
            }
            else {
                local_8 = 0;
            }
        }
    }
    return local_8;
}
