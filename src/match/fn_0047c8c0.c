// MATCH: exact
// Oracle function at virtual address 0x0047c8c0.

extern unsigned char DAT_00680380;
extern unsigned char DAT_0069ee10;
extern unsigned char DAT_006b9560;
extern unsigned char DAT_006daf00;
extern short DAT_006dc7e0;
extern int DAT_00718150;
extern int DAT_0071819c;
extern int DAT_007181a0;
extern int DAT_007181ec;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0047c8c0(unsigned int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        if ((&DAT_00680380)[local_8] == 0) {
            FUN_004091c0(0, (&DAT_00718150)[local_8] - 4, (&DAT_007181a0)[local_8] - 2, 0x28, 0x24,
                &DAT_006b9560);
        }
        if ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + local_8] != 0xff) {
            FUN_004091c0(0, (&DAT_00718150)[local_8], (&DAT_007181a0)[local_8], 0x20, 0x20, &DAT_006daf00);
        }
    }
    if (param_1 != 0) {
        FUN_0044d6a0(DAT_00718150, DAT_007181a0, (DAT_0071819c - DAT_00718150) + 0x20,
            (DAT_007181ec - DAT_007181a0) + 0x20);
    }
}
