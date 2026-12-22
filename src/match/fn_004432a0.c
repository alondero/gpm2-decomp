// MATCH: exact
// Oracle function at virtual address 0x004432a0.

int sprintf();
void redraw_text();

void redraw_number(int age, int x, int y, int width, int font)
{
    char text[20];

    sprintf(text, "%d", age);
    redraw_text(text, x, y, width, font);
    return;
}
