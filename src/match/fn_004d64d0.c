// MATCH: exact
// Oracle function at virtual address 0x004d64d0.

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_005c9490;
extern unsigned char DAT_005c94a0;
extern unsigned char DAT_005c94a4;
extern unsigned char DAT_00719a20;
extern char *DAT_006b75f0;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004d6b20(int param_1);

void FUN_004d64d0(int param_1, int param_2)
{
    struct {
        int tile;
        int local_8;
    } f;

    f.local_8 = param_1;
    f.tile = (unsigned char)((char *)DAT_006b75f0)[*(int *)(&DAT_005c94a4 + param_1 * 0xc) * 0x280 + *(int *)(&DAT_005c94a0 + param_1 * 0xc)];
    if (((param_2 & 2) == 0) && (param_1 == DAT_005c9490)) {
        f.local_8 = 4;
    }
    if ((FUN_004d6b20(param_1) == 5) && (((&DAT_0057b2e6)[0]) != param_1)) {
    }
    else {
        FUN_004091c0(f.local_8, *(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
            *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10, &DAT_00719a20);
    }
    if ((param_2 & 1) != 0) {
        FUN_0044d6a0(*(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
            *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10);
    }
}
