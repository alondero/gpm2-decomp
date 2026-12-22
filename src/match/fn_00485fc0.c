// MATCH: exact
// Oracle function at virtual address 0x00485fc0.

extern int DAT_00638ba8;
extern short DAT_0066d26a;

unsigned int FUN_00485fc0(int param_1)
{
    if ((param_1 < 0) || (DAT_0066d26a < param_1)) {
        return 0;
    }
    if (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
        return 0;
    }
    if (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
        return 0;
    }
    if (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x8d) {
        return 0;
    }
    if (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x13) {
        return 0;
    }
    if (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x8e) {
        return 0;
    }
    return 1;
}
