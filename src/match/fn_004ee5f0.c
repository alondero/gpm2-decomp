// MATCH: exact
// Oracle function at virtual address 0x004ee5f0.

extern int movie_picture;

void repeat_movie_pixel(int x, int y, char colour, unsigned short count)
{
    int the_movie_picture;

    the_movie_picture = movie_picture;
    the_movie_picture += y * 0x140;
    the_movie_picture += x;
    while (count-- != 0) {
        *(char *)(the_movie_picture) = colour;
        the_movie_picture++;
    }
}
