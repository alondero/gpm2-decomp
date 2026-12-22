// MATCH: exact
// Oracle function at virtual address 0x004a61e0.

extern char currency_glyph;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int format_money(char param_1, char *param_2, char *param_3, unsigned int param_4);

void draw_money(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5)
{
    unsigned char local_7c [120];

    format_money(currency_glyph, local_7c, param_1, param_2);
    draw_text(local_7c, param_3, param_4, param_5);
    return;
}
