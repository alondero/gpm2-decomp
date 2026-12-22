// MATCH: exact
// Oracle function at virtual address 0x00403830.

extern char grouped_text[];
int draw_text();
int _ltoa();

void draw_grouped_number(int number, int x, int y, int font)
{
    char pp;
    char *mm;
    int i;

    _ltoa(number, grouped_text, 0xa);
    mm = grouped_text;
    for (i = 0; i < 0x11; i++) {
        if (*mm == 0) {
            break;
        }
        mm++;
    }
    pp = (char)((i - 1) / 3);
    if (pp > 0) {
        grouped_text[i + pp] = 0;
        while (pp > 0) {
            i--;
            grouped_text[i + pp] = grouped_text[i];
            i--;
            grouped_text[i + pp] = grouped_text[i];
            i--;
            grouped_text[i + pp] = grouped_text[i];
            pp--;
            grouped_text[i + pp] = 0x2c;
        }
    }
    draw_text(grouped_text, x, y, font);
    return;
}
