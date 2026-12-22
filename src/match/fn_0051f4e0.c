// MATCH: exact
// Oracle function at virtual address 0x0051f4e0.

extern int DAT_00638ba8;
extern int DAT_0068ec62;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern char DAT_0068ec6e;
extern char DAT_006907c2;

void FUN_0051f4e0(int param_1, int param_2)
{
    *(short *)(param_1 * 0x606 + DAT_00638ba8) =
        (&DAT_0068ec6a)[*(short *)(&DAT_006907c2 + param_2 * 2) * 7] - 4;
    *(unsigned short *)(param_1 * 0x606 + 0x508 + DAT_00638ba8) =
        *(unsigned short *)(param_1 * 0x606 + DAT_00638ba8);
    *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) =
        (&DAT_0068ec6c)[*(short *)(&DAT_006907c2 + param_2 * 2) * 7] - 4;
    *(unsigned short *)(param_1 * 0x606 + 0x50a + DAT_00638ba8) =
        *(unsigned short *)(param_1 * 0x606 + 2 + DAT_00638ba8);
    *(unsigned short *)(param_1 * 0x606 + 10 + DAT_00638ba8) =
        *(unsigned short *)(&DAT_0068ec6e + *(short *)(&DAT_006907c2 + param_2 * 2) * 0xe);
    *(unsigned short *)(param_1 * 0x606 + 0x2c + DAT_00638ba8) = 0;
    *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) = *(short *)(&DAT_006907c2 + param_2 * 2) + 1;
    *(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8) =
        (short)((*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 0xbe) / DAT_0068ec62);
}
