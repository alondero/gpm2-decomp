// MATCH: exact
// Oracle function at virtual address 0x004e7f30.

extern int unused_0;
extern int unused_1;
extern char text_colour;
extern int draw_centred_text();
extern int text_width();
extern int strcpy();
extern int strlen();

void draw_wrapped_text(int text, int x, int y, char colour, int font, int right)
{
    int this_text;
    int local_2;
    int the_width;
    int k;
    char local_1;
    char local_3[200];

    local_2 = 0;
    this_text = (int)local_3;
    strcpy(this_text, text);
    do {
        the_width = text_width(this_text, font);
        if (the_width <= right) {
            text_colour = colour;
            draw_centred_text(this_text, x, y, font);
            local_2 = 1;
        }
        else {
            for (k = strlen(this_text) - 1; k >= 0; k--) {
                local_1 = *(char *)(k + this_text);
                if (local_1 == 0x20 || local_1 == 0x2d) {
                    *(char *)(k + this_text) = 0;
                    the_width = text_width(this_text, font);
                    if (the_width <= right) {
                        draw_centred_text(this_text, x, y, font);
                        if (font == 9 || font == 0xa) {
                            y += 0x1b;
                        }
                        else {
                            y += 0xf;
                        }
                        this_text += k + 1;
                        if (*(char *)(this_text) == 0) {
                            local_2 = 1;
                        }
                        break;
                    }
                    else {
                        *(char *)(k + this_text) = local_1;
                    }
                }
            }
        }
    } while (local_2 == 0);
}
