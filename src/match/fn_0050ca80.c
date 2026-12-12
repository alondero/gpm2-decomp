// MATCH: exact
// Oracle function at virtual address 0x0050ca80. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
void FUN_0050cbb0();

void FUN_0050ca80(int param_1, int param_2, int param_3)
{
    int ii;

    for (ii = 0; ii < 6; ii++) {
        if (DAT_00638ba8[ii * 3 + param_1 * 0x606 + 0x517] == 0 || param_2 == 6) {
            if (param_2 == 6) {
                ii = 7;
            }
            DAT_00638ba8[ii * 3 + param_1 * 0x606 + 0x517] = param_2;
            DAT_00638ba8[param_1 * 0x606 + 0x511] = ii;
            DAT_00638ba8[ii * 3 + param_1 * 0x606 + 0x518] = 0;
            DAT_00638ba8[ii * 3 + param_1 * 0x606 + 0x519] = 100;
            if (param_3 != 0) {
                FUN_0050cbb0(param_1);
            }
            break;
        }
    }
}
