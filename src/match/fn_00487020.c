// MATCH: exact
// Oracle function at virtual address 0x00487020.

extern unsigned char DAT_00638ba7;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00645dda;
extern unsigned char DAT_006b1ca2;
extern unsigned char DAT_006b1fac;

void FUN_00487020(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        *(unsigned short *)(local_8 * 0x606 + 0xc + DAT_00638ba8) =
            *(unsigned short *)(local_8 * 0x606 + 0x502 + DAT_00638ba8);
    }
    DAT_00645dda = (unsigned char)DAT_006b1fac;
    DAT_00638ba7 = (unsigned char)DAT_006b1ca2;
}
