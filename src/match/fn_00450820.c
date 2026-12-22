// MATCH: exact
// Oracle function at virtual address 0x00450820.

extern unsigned char DAT_006b4748;
extern unsigned int icon_bar_pictures;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);

void FUN_00450820(void)
{
    int count;

    count = 0;
    while ((count < 10 && ((unsigned char)(&DAT_006b4748)[count] != 0xfa))) {
        draw_picture((unsigned int)(unsigned char)(&DAT_006b4748)[count] * 2 + 1, count * 0x14, 0x15, 0x14, 0x14,
            icon_bar_pictures);
        count = count + 1;
    }
}
