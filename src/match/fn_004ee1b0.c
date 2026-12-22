// MATCH: exact
// STUCK: jge-to-end threading of the && second test (VC2 jump threading)
// Oracle function at virtual address 0x004ee1b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int movie_file;
extern unsigned int DAT_005b03ec;
extern int DAT_005b04ac;
extern int DAT_005b08dc;
extern int wanted_music;
extern int movie;
extern int _DAT_005b04b4;
int stop_movie(int run_callback);
int FUN_004eded0(void);
int FUN_004ee240(void);

void FUN_004ee1b0(void)
{
    if (((&DAT_005b04ac)[0] > DAT_005b08dc) || (FUN_004eded0() < 0)) {
        if (DAT_005b03ec != 0) {
            DAT_005b04ac = 1;
            FUN_004ee240();
            _llseek((&movie_file)[0], *(LONG *)(movie + 0x54), 0);
            FUN_004eded0();
        }
        else {
            if (wanted_music == 0) {
                _DAT_005b04b4 = 1;
                stop_movie(1);
            }
        }
    }
}
