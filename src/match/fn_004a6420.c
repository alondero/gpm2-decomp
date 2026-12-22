// MATCH: exact
// Oracle function at virtual address 0x004a6420.

extern char currency_glyph;
extern char DAT_0069eb10[];
int format_money(char, int, int, int);

char *prefixed_money_text_2(int prefix, int amount)
{
    format_money(currency_glyph, DAT_0069eb10, prefix, amount);
    return DAT_0069eb10;
}
