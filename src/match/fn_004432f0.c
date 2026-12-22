// MATCH: exact
// Oracle function at virtual address 0x004432f0.

int sprintf();
void redraw_text();

void redraw_long_number(int param_1, int x, int y, int width, int font)
{
    char text[20];

    sprintf(text, "%ld", param_1);
    redraw_text(text, x, y, width, font);
    return;
}
