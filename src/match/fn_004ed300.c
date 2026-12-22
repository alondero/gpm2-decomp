// MATCH: exact
// Oracle function at virtual address 0x004ed300.

extern unsigned int movie_picture;
extern short DAT_005b03dc;
extern unsigned int movie_loops;
extern unsigned char DAT_005b03f0;
extern unsigned short DAT_005b03f8;
extern unsigned short DAT_005b03fa;
extern unsigned int DAT_005b047c;
extern unsigned int DAT_005b0480;
extern unsigned int movie_frame;
extern unsigned int movie_x;
extern unsigned int DAT_005b04b8;
extern int DAT_005b04c4;
extern unsigned char DAT_005b04d0;
extern unsigned int movie_width;
extern unsigned int movie_y;
extern unsigned int DAT_005b08dc;
extern unsigned int movie_height;
extern unsigned int window_dc;
extern unsigned int movie;
extern unsigned short _DAT_005b0478;
extern unsigned short _DAT_005b047a;
extern unsigned int _DAT_005b04b4;
extern unsigned int _DAT_005b04bc;
extern char s_flis_6b_fli_0071b1d0[];
int start_movie_timer(void);
int open_movie(int buffer, char *text);
int stop_movie(int run_callback);
int next_movie_frame(void);
int open_movie_script(char *name);
unsigned int create_movie_picture(unsigned int colours);
int __stdcall WinGSetDIBColorTable(int, int, int, int);
int _stricmp();

unsigned int
play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y,
    unsigned int flags, unsigned int callback)
{
    int iVar1;

    stop_movie(0);
    DAT_005b047c = callback;
    _DAT_005b04b4 = 0;
    movie_loops = 0;
    _DAT_005b04bc = flags;
    iVar1 = open_movie(&DAT_005b03f0, name);
    if ((iVar1 >= 0) && (0 < open_movie_script(script))) {
        if (create_movie_picture(&DAT_005b04d0) == 0) {
            stop_movie(1);
            return 0;
        }
        WinGSetDIBColorTable(window_dc, 0, 0x100, &DAT_005b04d0);
        if ((flags & 0x200) != 0) {
            _DAT_005b0478 = 0;
            _DAT_005b047a = 0;
            DAT_005b04b8 = 0xa0;
            DAT_005b04c4 = 0x82;
        }
        else {
            DAT_005b04b8 = x;
            DAT_005b04c4 = y;
            _DAT_005b0478 = 0;
            _DAT_005b047a = 0;
        }
        movie_x = 0;
        movie_y = 0;
        movie_picture = DAT_005b0480;
        movie_width = (unsigned int)DAT_005b03f8;
        movie_height = (unsigned int)DAT_005b03fa;
        movie = &DAT_005b03f0;
        DAT_005b08dc = (unsigned int)*(unsigned short *)((char *)movie + 6);
        if (_stricmp(name, s_flis_6b_fli_0071b1d0) == 0) {
            DAT_005b08dc = 0x27;
        }
        movie_frame = 1;
        next_movie_frame();
        DAT_005b03dc = (unsigned short)(1000 / (int)rate);
        if (start_movie_timer() == 1) {
            return 1;
        }
    }
    return 0;
}
