// MATCH: exact
// Oracle function at virtual address 0x004a6230.

extern unsigned char currency_glyph;
int draw_text();
int text_width(int param_1, unsigned int param_2);
int format_money(char param_1, char *param_2, char *param_3, unsigned int param_4);

void FUN_004a6230(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4,
    unsigned int param_5)
{
    unsigned char local_7c [120];

    format_money(currency_glyph, local_7c, param_1, param_2);
    draw_text(local_7c, param_3 - text_width(local_7c, param_5), param_4, param_5);
    return;
}
