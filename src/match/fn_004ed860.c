// MATCH: exact
// Oracle function at virtual address 0x004ed860.

extern int movie_x;
extern int movie_y;
extern int copy_movie_pixels(int, int, int, short);
extern int repeat_movie_pixel(int, int, char, short);

void draw_movie_line_changes(int pixels)
{
    short local_8;
    unsigned char local_12;
    char count_2;
    int pixels_7;
    int x;
    int the_pixels;
    int the_count;
    int pixels_2;

    pixels_7 = pixels;
    pixels_2 = pixels_7 + 4;
    x = 0;
    the_count = 0;
    the_count = *(short *)(pixels_7) + movie_y;
    pixels_7 += 2;
    local_8 = *(short *)(pixels_7);
    while (--local_8 >= 0 && x < 0x280) {
        x = movie_x;
        local_12 = *(char *)(pixels_2);
        pixels_2++;
        while (local_12 > 0 && x < 0x280) {
            x += *(unsigned char *)(pixels_2);
            pixels_2++;
            count_2 = *(char *)(pixels_2);
            pixels_2++;
            if (count_2 < 0) {
                count_2 = -count_2;
                the_pixels = pixels_2;
                pixels_2++;
                repeat_movie_pixel(x, the_count, *(char *)(the_pixels), count_2);
                x += count_2;
                local_12 = local_12 - 1;
            }
            else {
                copy_movie_pixels(x, the_count, pixels_2, count_2);
                pixels_2 += count_2;
                x += count_2;
                local_12--;
            }
        }
        the_count++;
    }
}
