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
extern unsigned char DAT_005b0490;
extern int DAT_005b04a4;
extern int movie_script_frame;
extern unsigned char DAT_005b08e0;
extern unsigned char DAT_005b0a70;
extern unsigned char DAT_005b0a90;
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
    DAT_005b04a4 = atoi(f.text);
    for (; f.i < (DAT_005b04a4 + 0); f.i = f.i + 1) {
        fgets(&DAT_005b08e0 + f.i * 0x50, 0x62, movie_script);
        f.length = strlen(&DAT_005b08e0 + f.i * 0x50);
        *(unsigned char *)(f.length + (int)&DAT_005b08e0 - 1 + f.i * 0x50) = 0;
        fgets(f.text, 0x62, movie_script);
        *(int *)(&DAT_005b0490 + f.i * 4) = atoi(f.text);
        fgets(f.text, 0x62, movie_script);
        *(int *)(&DAT_005b0a70 + f.i * 4) = atoi(f.text);
        fgets(f.text, 0x62, movie_script);
        *(int *)(&DAT_005b0a90 + f.i * 4) = atoi(f.text);
    }
function_end:
    ;
}
