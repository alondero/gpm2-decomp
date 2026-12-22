// MATCH: exact
// Oracle function at virtual address 0x004a6370.

extern char currency_symbol;
extern char DAT_0069eaf0[];
extern int DAT_00718b5c;
int format_money(char, int, int, int);

char *money_text(int param_1)
{
    format_money(currency_symbol, DAT_0069eaf0, &DAT_00718b5c, param_1);
    return DAT_0069eaf0;
}
