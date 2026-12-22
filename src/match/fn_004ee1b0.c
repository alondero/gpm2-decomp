// MATCH: exact
// STUCK: jge-to-end threading of the && second test (VC2 jump threading)
// Oracle function at virtual address 0x004ee1b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int movie_file;
extern unsigned int movie_loops;
extern int movie_frame;
extern int movie_last_frame;
extern int wanted_music;
extern int movie;
extern int movie_played_to_end;
int stop_movie(int run_callback);
int next_movie_frame(void);
int skip_first_movie_frame(void);

void movie_step(void)
{
    if ((movie_frame > movie_last_frame) || (next_movie_frame() < 0)) {
        if (movie_loops != 0) {
            movie_frame = 1;
            skip_first_movie_frame();
            _llseek(movie_file, *(LONG *)(movie + 0x54), 0);
            next_movie_frame();
        }
        else {
            if (wanted_music == 0) {
                movie_played_to_end = 1;
                stop_movie(1);
            }
        }
    }
}
