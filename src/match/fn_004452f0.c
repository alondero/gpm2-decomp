// MATCH: exact
// Oracle function at virtual address 0x004452f0.

extern unsigned char DAT_006b4710;
extern unsigned char DAT_006b472c;
extern int DAT_006be73c;
extern unsigned int DAT_006f7378;
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);

void FUN_004452f0(int param_1)
{
    if (param_1 < 9) {
        draw_shadowed_picture(param_1 * 2 + 1, (int)*(short *)(&DAT_006b4710 + param_1 * 2),
            (int)*(short *)(&DAT_006b472c + param_1 * 2), 0x3c, 0x2c, (&DAT_006be73c)[0]);
    }
    else {
        draw_shadowed_picture((param_1 - 8) * 2 + 1, (int)*(short *)(&DAT_006b4710 + param_1 * 2),
            (int)*(short *)(&DAT_006b472c + param_1 * 2), 0x3c, 0x2c, (&DAT_006f7378)[0]);
    }
}
