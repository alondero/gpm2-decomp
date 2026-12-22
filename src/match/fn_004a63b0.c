// MATCH: exact
// Oracle function at virtual address 0x004a63b0.

extern char currency_symbol;
extern char DAT_0069eb10[];
extern int DAT_00718b60;
int format_money(char, int, int, int);

char *money_text_2(int param_1)
{
    format_money(currency_symbol, DAT_0069eb10, &DAT_00718b60, param_1);
    return DAT_0069eb10;
}
