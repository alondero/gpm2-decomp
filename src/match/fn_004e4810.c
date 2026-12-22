// MATCH: exact
// Oracle function at virtual address 0x004e4810.

int draw_text();

int draw_text_pair(int label, int text, int x, int y)
{
    x = draw_text(label, x, y, 4);
    x = draw_text(text, x + 3, y, 6);
    return x;
}
