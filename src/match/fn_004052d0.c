// MATCH: exact
// Oracle function at virtual address 0x004052d0.

extern unsigned int framebuffer;
extern unsigned int glyph_index;

void draw_dashed_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    int local_8;
    int this_cache_y;
    int the_cache_x;
    unsigned char *screen_2;
    int the_count;

    screen_2 = (unsigned char *)framebuffer;
    the_cache_x = param_1;
    this_cache_y = param_2;
    glyph_index = param_5;
    if (param_2 == param_4) {
        if (param_3 < param_1) {
            the_count = param_1;
            param_1 = param_3;
            param_3 = the_count;
        }
        local_8 = param_3 - param_1;
        screen_2 += this_cache_y * 0x280 + the_cache_x;
        the_count = 0;
        do {
            if (the_count < 2) {
                *screen_2 = (unsigned char)glyph_index;
            }
            screen_2 = screen_2 + 1;
            local_8 = local_8 - 1;
            the_count = the_count + 1;
            if (the_count >= 4) {
                the_count = 0;
            }
        } while (0 < local_8);
        goto function_end;
    }
    if (param_1 == param_3) {
        if (param_4 < param_2) {
            the_count = param_2;
            param_2 = param_4;
            param_4 = the_count;
        }
        local_8 = param_4 - param_2;
        screen_2 += this_cache_y * 0x280 + the_cache_x;
        the_count = 0;
        do {
            if (the_count < 2) {
                *screen_2 = (unsigned char)glyph_index;
            }
            screen_2 = screen_2 + 0x280;
            local_8 = local_8 - 1;
            the_count = the_count + 1;
            if (the_count >= 4) {
                the_count = 0;
            }
        } while (0 < local_8);
        goto function_end;
    }
function_end:
    ;
}
