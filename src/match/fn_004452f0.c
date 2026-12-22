// MATCH: exact
// Oracle function at virtual address 0x004452f0.

extern unsigned char main_button_x;
extern unsigned char main_button_y;
extern int main_button_pictures;
extern unsigned int large_buttons;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_main_button(int button)
{
    if (button < 9) {
        draw_shadowed_picture(button * 2 + 1, (int)*(short *)(&main_button_x + button * 2),
            (int)*(short *)(&main_button_y + button * 2), 0x3c, 0x2c, (&main_button_pictures)[0]);
    }
    else {
        draw_shadowed_picture((button - 8) * 2 + 1, (int)*(short *)(&main_button_x + button * 2),
            (int)*(short *)(&main_button_y + button * 2), 0x3c, 0x2c, (&large_buttons)[0]);
    }
}
