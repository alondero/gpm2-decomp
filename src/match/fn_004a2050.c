// MATCH: exact
// Oracle function at virtual address 0x004a2050.

typedef int code();

int fade_to_black(code *callback);
int hide_windows(void);
int show_windows(void);

void hide_and_fade(unsigned int callback, int show)
{
    hide_windows();
    fade_to_black(callback);
    if (show != 0) {
        show_windows();
    }
}
