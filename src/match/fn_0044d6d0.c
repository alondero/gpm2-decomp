// MATCH: exact
// Oracle function at virtual address 0x0044d6d0.

extern unsigned int current_window;
extern char race_page_open;
extern char session_started;
extern int window_handle;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int resume_race_clock(void);
int stop_race_clock(void);

unsigned int FUN_0044d6d0(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags)
{
    struct {
        char saved;
        char padding[3];
        int result;
        int context_copy;
        int state_copy;
    } f;

    f.state_copy = current_window;
    f.context_copy = window_handle;
    f.saved = race_page_open;
    race_page_open = 0;
    stop_race_clock();
    f.result = show_message(window_handle, text, title, flags);
    race_page_open = f.saved;
    if ((int)(char)session_started == 1) {
        if ((unsigned int)(unsigned char)race_page_open == 1) {
            resume_race_clock();
        }
    }
    return f.result;
}
