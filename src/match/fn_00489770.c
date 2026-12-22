// MATCH: exact
// Oracle function at virtual address 0x00489770.

extern unsigned int DAT_00638ba8;

void FUN_00489770(void)
{
    int local_8;

    local_8 = 0;
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        *(unsigned short *)(local_8 * 0x606 + 0x57c + DAT_00638ba8) = 0xffff;
        *(unsigned short *)(local_8 * 0x606 + 0x588 + DAT_00638ba8) = 0xffff;
        *(unsigned short *)(local_8 * 0x606 + 0x594 + DAT_00638ba8) = 0xffff;
    }
}
