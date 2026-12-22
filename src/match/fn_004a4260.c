// MATCH: exact
// Oracle function at virtual address 0x004a4260.

extern char text_colour;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_004a4260(int param_1, unsigned int param_2, unsigned char param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7)
{
    text_colour = param_3;
    param_5 = draw_text(param_1, param_5, param_6, param_7) + 3;
    text_colour = param_4;
    draw_text(param_2, param_5, param_6, param_7);
    return;
}
