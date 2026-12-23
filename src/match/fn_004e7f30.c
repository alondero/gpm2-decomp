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
    int flag_9;
    int width_a;
    int k;
    char break_letter;
    char line_text[200];

    flag_9 = 0;
    this_text = (int)line_text;
    strcpy(this_text, text);
    do {
        width_a = text_width(this_text, font);
        if (width_a <= right) {
            text_colour = colour;
            draw_centred_text(this_text, x, y, font);
            flag_9 = 1;
        }
        else {
            for (k = strlen(this_text) - 1; k >= 0; k--) {
                break_letter = *(char *)(k + this_text);
                if (break_letter == 0x20 || break_letter == 0x2d) {
                    *(char *)(k + this_text) = 0;
                    width_a = text_width(this_text, font);
                    if (width_a <= right) {
                        draw_centred_text(this_text, x, y, font);
                        if (font == 9 || font == 0xa) {
                            y += 0x1b;
                        }
                        else {
                            y += 0xf;
                        }
                        this_text += k + 1;
                        if (*(char *)(this_text) == 0) {
                            flag_9 = 1;
                        }
                        break;
                    }
                    else {
                        *(char *)(k + this_text) = break_letter;
                    }
                }
            }
        }
    } while (flag_9 == 0);
}
