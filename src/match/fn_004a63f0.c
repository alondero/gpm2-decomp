// MATCH: exact
// Oracle function at virtual address 0x004a63f0.

extern char currency_glyph;
extern char DAT_0069eaf0[];
int format_money(char, int, int, int);

char *prefixed_money_text(int param_1, int param_2)
{
    format_money(currency_glyph, DAT_0069eaf0, param_1, param_2);
    return DAT_0069eaf0;
}
