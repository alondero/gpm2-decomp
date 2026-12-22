// MATCH: exact
// Oracle function at virtual address 0x00450820.

extern unsigned char DAT_006b4748;
extern unsigned int icon_bar_pictures;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);

void FUN_00450820(void)
{
    int local_8;

    local_8 = 0;
    while ((local_8 < 10 && ((unsigned char)(&DAT_006b4748)[local_8] != 0xfa))) {
        draw_picture((unsigned int)(unsigned char)(&DAT_006b4748)[local_8] * 2 + 1, local_8 * 0x14, 0x15, 0x14, 0x14,
            icon_bar_pictures);
        local_8 = local_8 + 1;
    }
}
