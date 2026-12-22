// MATCH: exact
// Oracle function at virtual address 0x004a63f0.

extern char currency_glyph;
extern char DAT_0069eaf0[];
int format_money(char, int, int, int);

char *prefixed_money_text(int prefix, int amount)
{
    format_money(currency_glyph, DAT_0069eaf0, prefix, amount);
    return DAT_0069eaf0;
}
