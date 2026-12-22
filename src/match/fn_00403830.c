// MATCH: exact
// Oracle function at virtual address 0x00403830.

extern char DAT_006dbc60[];
int draw_text();
int _ltoa();

void draw_grouped_number(int number, int x, int y, int font)
{
    char pp;
    char *mm;
    int i;

    _ltoa(number, DAT_006dbc60, 0xa);
    mm = DAT_006dbc60;
    for (i = 0; i < 0x11; i++) {
        if (*mm == 0) {
            break;
        }
        mm++;
    }
    pp = (char)((i - 1) / 3);
    if (pp > 0) {
        DAT_006dbc60[i + pp] = 0;
        while (pp > 0) {
            i--;
            DAT_006dbc60[i + pp] = DAT_006dbc60[i];
            i--;
            DAT_006dbc60[i + pp] = DAT_006dbc60[i];
            i--;
            DAT_006dbc60[i + pp] = DAT_006dbc60[i];
            pp--;
            DAT_006dbc60[i + pp] = 0x2c;
        }
    }
    draw_text(DAT_006dbc60, x, y, font);
    return;
}
