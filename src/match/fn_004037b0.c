// MATCH: exact
// Oracle function at virtual address 0x004037b0.

extern int DAT_006dbc60;
int draw_text();
int _itoa();

int draw_number(int number, int x, int y, int font)
{
    _itoa(number, &DAT_006dbc60, 0xa);
    return draw_text(&DAT_006dbc60, x, y, font);
}
