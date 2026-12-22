// MATCH: exact
// Oracle function at virtual address 0x0044d6d0.

extern unsigned int current_window;
extern char race_page_open;
extern char session_started;
extern int window_handle;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int resume_race_clock(void);
int stop_race_clock(void);

unsigned int FUN_0044d6d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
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
    f.result = show_message(window_handle, param_2, param_3, param_4);
    race_page_open = f.saved;
    if ((int)(char)session_started == 1) {
        if ((unsigned int)(unsigned char)race_page_open == 1) {
            resume_race_clock();
        }
    }
    return f.result;
}
