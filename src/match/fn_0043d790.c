// MATCH: exact
// Oracle function at virtual address 0x0043d790.

extern char currency_symbol;
extern char currency_glyph;
extern short DAT_00716250;

void FUN_0043d790(void)
{
    switch ((int)DAT_00716250) {
    case 0:
        currency_glyph = 0x24;
        currency_symbol = 0x24;
        break;
    case 1:
        currency_glyph = 0x7b;
        currency_symbol = 0xa3;
        break;
    case 2:
        currency_glyph = 0x7c;
        currency_symbol = 0xa5;
        break;
    }
}
