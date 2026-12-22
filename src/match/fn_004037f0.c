// MATCH: exact
// Oracle function at virtual address 0x004037f0.

extern int grouped_text;
int draw_text();
int _ltoa();

int FUN_004037f0(int a1, int x, int y, int font)
{
    _ltoa(a1, &grouped_text, 0xa);
    return draw_text(&grouped_text, x, y, font);
}
