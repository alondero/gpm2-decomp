// MATCH: exact
// Oracle function at virtual address 0x004a6420.

extern char currency_glyph;
extern char DAT_0069eb10[];
int format_money(char, int, int, int);

char *FUN_004a6420(int param_1, int param_2)
{
    format_money(currency_glyph, DAT_0069eb10, param_1, param_2);
    return DAT_0069eb10;
}
