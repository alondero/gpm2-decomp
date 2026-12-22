// MATCH: exact
// Oracle function at virtual address 0x004037f0.

extern int DAT_006dbc60;
int draw_text();
int _ltoa();

int FUN_004037f0(int a1, int x, int y, int font)
{
    _ltoa(a1, &DAT_006dbc60, 0xa);
    return draw_text(&DAT_006dbc60, x, y, font);
}
