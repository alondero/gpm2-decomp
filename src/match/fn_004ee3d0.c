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

extern int unused_0;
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
    struct frame {
        size_t length;
        int i;
        char text [100];
    } f;

    f.i = 0;
    fgets(f.text, 0x62, movie_script);
    goto parse_header;
    movie_script_frame = movie_script_frame - 1;
    goto function_end;
parse_header:
    movie_script_frame = atoi(f.text);
    fgets(f.text, 0x62, movie_script);
    movie_caption_lines = atoi(f.text);
    for (; f.i < (movie_caption_lines + 0); f.i = f.i + 1) {
        fgets(&movie_caption_text + f.i * 0x50, 0x62, movie_script);
        f.length = strlen(&movie_caption_text + f.i * 0x50);
        *(unsigned char *)(f.length + (int)&movie_caption_text - 1 + f.i * 0x50) = 0;
        fgets(f.text, 0x62, movie_script);
        *(int *)(&movie_caption_starts + f.i * 4) = atoi(f.text);
        fgets(f.text, 0x62, movie_script);
        *(int *)(&movie_caption_ends + f.i * 4) = atoi(f.text);
        fgets(f.text, 0x62, movie_script);
        *(int *)(&movie_caption_colours + f.i * 4) = atoi(f.text);
    }
function_end:
    ;
}
