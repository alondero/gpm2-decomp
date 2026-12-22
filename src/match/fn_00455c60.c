// MATCH: exact
// Oracle function at virtual address 0x00455c60.

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47a2;
extern unsigned char DAT_006b47a4;
extern unsigned char DAT_006b47a6;
extern unsigned char DAT_006b47aa;

void FUN_00455c60(void)
{
    int divisor;
    int index;

    index = 0;
    divisor = 100 / (*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) - 1);
    for (; index < *(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0);
        index = index + 1) {
        *(short *)(&DAT_006b479c + DAT_0069c994 * 0x1b0 + (&index)[0] * 2 + DAT_0069c998 * 0x90) =
            (index + 1) * divisor;
    }
    if (*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) == 7) {
        *(unsigned short *)(&DAT_006b47a2 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) = 0x43;
        *(unsigned short *)(&DAT_006b47a4 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) = 0x53;
        *(unsigned short *)(&DAT_006b47a6 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) = 0x61;
    }
}
