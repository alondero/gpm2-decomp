// MATCH: exact
// Oracle function at virtual address 0x004a6290.

extern unsigned char currency_glyph;
int FUN_00443340(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int format_money(char param_1, char *param_2, char *param_3, unsigned int param_4);
int memchr();

void FUN_004a6290(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5, unsigned int param_6)
{
    struct {
        unsigned char first[20];
        void *result;
        unsigned char buf[120];
    } s;

    s.result = memchr(s.first, 0, 100);
    format_money(currency_glyph, s.buf, param_1, param_2);
    FUN_00443340(s.buf, param_3, param_4, param_5, param_6);
    return;
}
