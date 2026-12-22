// MATCH: exact
// Oracle function at virtual address 0x004a0930.

extern int DAT_00638ba8;
extern short DAT_0066d3b4;

int FUN_004a0930(int param_1, int param_2)
{
    int iVar1;

    if (param_2 == -1) {
        return 100;
    }
    if (*(short *)(param_2 * 0x606 + 4 + DAT_00638ba8) <
        *(short *)(param_1 * 0x606 + 4 + DAT_00638ba8)) {
        iVar1 = ((int)*(short *)(param_2 * 0x606 + 4 + DAT_00638ba8) + (int)DAT_0066d3b4) -
            (int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8);
    }
    else {
        iVar1 = (int)*(short *)(param_2 * 0x606 + 4 + DAT_00638ba8) -
            (int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8);
    }
    return iVar1;
}
