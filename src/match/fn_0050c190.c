// MATCH: exact
// Oracle function at virtual address 0x0050c190. Workflow: docs/MATCHING.md

extern unsigned char DAT_006adb22[];
extern unsigned char *DAT_00638ba8;
int FUN_004417d0();
void FUN_0050c2f0();

void FUN_0050c190(int param_1)
{
    if (DAT_006adb22[param_1 * 174] == 2) {
        param_1 = 0x4e;
    } else {
        param_1 = FUN_004417d0(DAT_006adb22[param_1 * 174 - 1],2);
        if (param_1 != 0) {
            *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x22) = (short)(param_1 - 1);
        } else {
            *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x22) = 0x4e;
        }
    }
    if (param_1 == 0x4e) {
        return;
    }
    *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x22) = (short)param_1;
    *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x4fc) = 0x270f;
    *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x4fe) = 0x270f;
    *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x500) = 0x270f;
    *(short *)(DAT_00638ba8 + param_1 * 0x606 + 0x502) = 0;
    FUN_0050c2f0();
}
