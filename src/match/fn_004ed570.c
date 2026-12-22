// MATCH: exact
// Oracle function at virtual address 0x004ed570.

extern unsigned int DAT_005b03ec;
int start_page_timer(unsigned int callback, unsigned int rate);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int FUN_004ee1b0(void);

int FUN_004ed570(unsigned int name, unsigned int script, unsigned int rate, unsigned int x,
    unsigned int y, unsigned int flags, unsigned int callback)
{
    int result;

    result = 0;
    if ((int)play_movie(name, script, rate, x, y, flags, callback) == 1) {
        start_page_timer(FUN_004ee1b0, rate);
        result = 1;
        DAT_005b03ec = 1;
    }
    return result;
}
