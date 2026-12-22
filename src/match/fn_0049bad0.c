// MATCH: exact
// Oracle function at virtual address 0x0049bad0.

extern int DAT_00638ba8;
extern short DAT_0066d26a;

void FUN_0049bad0(int param_1)
{
    int local_8;

    local_8 = 0;
    goto test;
loop:
    *(unsigned short *)(local_8 * 0x606 - -0x10 + DAT_00638ba8) = 0;
    local_8 = local_8 + 1;
test:
    if (local_8 < DAT_0066d26a) goto loop;
    *(unsigned short *)(local_8 * 0x606 - -6 + DAT_00638ba8) = 0x82;
    *(unsigned short *)(param_1 * 0x606 - -10 + DAT_00638ba8) = 0xc;
    *(short *)(param_1 * 0x606 + DAT_00638ba8) = param_1 * 0xc + 0x14;
    *(unsigned short *)(param_1 * 0x606 - -2 + DAT_00638ba8) = 0x186;
}
