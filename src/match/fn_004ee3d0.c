// MATCH: exact
// Oracle function at virtual address 0x004ee3d0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define fgets fgets_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef atoi
#undef fgets
#undef strlen

extern int movie_script;
extern unsigned char movie_caption_starts;
extern int movie_caption_lines;
extern int movie_script_frame;
extern unsigned char movie_caption_text;
extern unsigned char movie_caption_ends;
extern unsigned char movie_caption_colours;
int atoi();
int fgets();
int strlen();

void read_movie_script_line(void)
{
    int i;
    char the_text[100];
    size_t the_length;

    i = 0;
    fgets(the_text, 0x62, movie_script);
    goto parse_header;
    movie_script_frame = movie_script_frame - 1;
    goto function_end;
parse_header:
    movie_script_frame = atoi(the_text);
    fgets(the_text, 0x62, movie_script);
    movie_caption_lines = atoi(the_text);
    for (; i < movie_caption_lines; i = i + 1) {
        fgets(&movie_caption_text + i * 0x50, 0x62, movie_script);
        the_length = strlen(&movie_caption_text + i * 0x50);
        *(unsigned char *)(the_length + (int)&movie_caption_text - 1 + i * 0x50) = 0;
        fgets(the_text, 0x62, movie_script);
        *(int *)(&movie_caption_starts + i * 4) = atoi(the_text);
        fgets(the_text, 0x62, movie_script);
        *(int *)(&movie_caption_ends + i * 4) = atoi(the_text);
        fgets(the_text, 0x62, movie_script);
        *(int *)(&movie_caption_colours + i * 4) = atoi(the_text);
    }
function_end:
    ;
}
