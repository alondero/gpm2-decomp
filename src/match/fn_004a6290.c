// MATCH: exact
// Oracle function at virtual address 0x004a6290.

extern unsigned char currency_glyph;
int draw_shaded_text(unsigned int text, unsigned int x, unsigned int y, unsigned int width, unsigned int shade);
int format_money(char currency, char *text, char *prefix, unsigned int amount);
int memchr();

void draw_shaded_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y,
    unsigned int width, unsigned int shade)
{
    struct {
        unsigned char first[20];
        void *result;
        unsigned char buf[120];
    } s;

    s.result = memchr(s.first, 0, 100);
    format_money(currency_glyph, s.buf, prefix, amount);
    draw_shaded_text(s.buf, x, y, width, shade);
    return;
}
