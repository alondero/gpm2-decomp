// MATCH: exact
// Oracle function at virtual address 0x0046aad0.

extern unsigned int DAT_00680f60;
extern unsigned int DAT_0068118c;
extern unsigned char DAT_00690a10;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b4796;
extern unsigned char DAT_006b4798;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006b47f2;
extern unsigned char DAT_006b47f6;
extern unsigned char DAT_00717c68;
extern unsigned char DAT_00717c6c;
extern unsigned char DAT_00717c70;
extern unsigned char DAT_00717c74;
int FUN_0044ff50(int param_1);
int sprintf();

void FUN_0046aad0(void)
{
    int iVar1;

    DAT_0068118c = (*(short *)(&DAT_006b47ac + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) *
        0x1fc) / 0x80 + 0x18;
    DAT_00680f60 = 0x152 - *(short *)(&DAT_006b47f2 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0);
    iVar1 = FUN_0044ff50(4);
    sprintf(&DAT_00690a10 + iVar1 * 0x32, &DAT_00717c68,
        (int)*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
    iVar1 = FUN_0044ff50(0x2a);
    sprintf(&DAT_00690a10 + iVar1 * 0x32, &DAT_00717c6c,
        (int)*(short *)(&DAT_006b47f6 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
    iVar1 = FUN_0044ff50(0x17);
    sprintf(&DAT_00690a10 + iVar1 * 0x32, &DAT_00717c70,
        (int)*(short *)(&DAT_006b4798 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
    iVar1 = FUN_0044ff50(0xd);
    sprintf(&DAT_00690a10 + iVar1 * 0x32, &DAT_00717c74,
        (int)*(short *)(&DAT_006b4796 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
}
