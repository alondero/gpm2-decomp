// MATCH: exact
// Oracle function at virtual address 0x0049a8f0.

extern unsigned int DAT_00638ba8;

void FUN_0049a8f0(int param_1, int param_2)
{
    unsigned short *local_8;
    switch(param_2) {
    case 0:
        local_8 = (unsigned short *)(param_1 * 0x606 + DAT_00638ba8 + 0x594);
        break;
    case 1:
        local_8 = (unsigned short *)(param_1 * 0x606 + DAT_00638ba8 + 0x57c);
        break;
    case 2:
        local_8 = (unsigned short *)(param_1 * 0x606 + DAT_00638ba8 + 0x588);
        break;
    }
    *local_8 = (unsigned short)*(unsigned char *)(param_1 * 0x606 - -0x21 + DAT_00638ba8);
    local_8[1] = *(unsigned short *)(param_1 * 0x606 - -0x4ea + DAT_00638ba8);
    local_8[2] = *(unsigned short *)(param_1 * 0x606 - -0x4ec + DAT_00638ba8);
    local_8[3] = *(unsigned short *)(param_1 * 0x606 - -0x4ee + DAT_00638ba8);
    local_8[4] = *(unsigned short *)(param_1 * 0x606 - -0x4f0 + DAT_00638ba8);
    *(unsigned char *)(param_1 * 0x606 - -0x5a0 + DAT_00638ba8) = (unsigned char)param_2;
    *(unsigned char *)(param_1 * 0x606 - -0x5a0 + DAT_00638ba8) = 0;
}
