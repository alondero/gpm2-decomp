// MATCH: exact
// Oracle function at virtual address 0x00403d00.

int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);

void draw_centred_text(unsigned int text_2, int x, unsigned int y, unsigned int font)
{
    struct {
        int width;
        unsigned int text;
    } local;

    local.text = text_2;
    local.width = 0;
    local.width = text_width(text_2, font);
    x = x - (local.width >> 1);
    draw_text(text_2, x, y, font);
    return;
}
