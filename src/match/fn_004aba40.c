// MATCH: exact
// Oracle function at virtual address 0x004aba40.

extern unsigned int DAT_00638ba8;

unsigned char FUN_004aba40(int param_1)
{
    if (((int)*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
        ((int)*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x85) ||
        ((int)*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x86)) {
        return 1;
    }
    else {
        return 0;
    }
}
