// MATCH: exact
// Oracle function at virtual address 0x004452f0.

extern unsigned char main_button_x;
extern unsigned char main_button_y;
extern int DAT_006be73c;
extern unsigned int large_buttons;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void FUN_004452f0(int param_1)
{
    if (param_1 < 9) {
        draw_shadowed_picture(param_1 * 2 + 1, (int)*(short *)(&main_button_x + param_1 * 2),
            (int)*(short *)(&main_button_y + param_1 * 2), 0x3c, 0x2c, (&DAT_006be73c)[0]);
    }
    else {
        draw_shadowed_picture((param_1 - 8) * 2 + 1, (int)*(short *)(&main_button_x + param_1 * 2),
            (int)*(short *)(&main_button_y + param_1 * 2), 0x3c, 0x2c, (&large_buttons)[0]);
    }
}
