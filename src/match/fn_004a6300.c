// MATCH: exact
// Oracle function at virtual address 0x004a6300.

extern unsigned char currency_glyph;
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int format_money(char currency, char *text, char *prefix, unsigned int amount);
int memchr();

void redraw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y,
    unsigned int width, unsigned int font)
{
    struct {
        unsigned char first[20];
        void *result;
        unsigned char buf[120];
    } s;

    s.result = memchr(s.first, 0, 100);
    format_money(currency_glyph, s.buf, prefix, amount);
    redraw_text(s.buf, x, y, width, font);
    return;
}
