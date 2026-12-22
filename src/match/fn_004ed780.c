// MATCH: exact
// Oracle function at virtual address 0x004ed780.

extern int unused_0;
extern int unused_1;
extern int movie_x;
extern int movie_width;
extern int movie_y;
extern int movie_height;
extern int copy_movie_pixels(int, int, int, short);
extern int repeat_movie_pixel(int, int, char, short);

void draw_movie_runs(int pixels)
{
    int local_8;
    int pixels_2;
    int the_pixels;
    int x;
    int local_1;
    int y;
    char the_count;

    local_1 = movie_height;
    pixels_2 = pixels;
    y = movie_y;
    local_8 = movie_width + movie_x;
    while (--local_1 >= 0) {
        x = movie_x;
        pixels_2++;
        the_count = 0;
        while (((x += the_count)) < local_8) {
            the_count = *(char *)(pixels_2);
            pixels_2++;
            if (the_count >= 0) {
                the_pixels = pixels_2;
                pixels_2++;
                repeat_movie_pixel(x, y, *(char *)(the_pixels), the_count);
            }
            else {
                the_count = -the_count;
                copy_movie_pixels(x, y, pixels_2, the_count);
                pixels_2 += the_count;
            }
        }
        y++;
    }
    return;
}
