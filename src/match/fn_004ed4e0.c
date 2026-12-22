// MATCH: exact
// Oracle function at virtual address 0x004ed4e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef unsigned int UINT_PTR;

extern unsigned short DAT_005b03dc;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern char s_FLI_Play_0071b1dc[];
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int stop_movie(int run_callback);

int start_movie_timer(void)
{
    int text_3;

    UINT_PTR UVar1;

    UVar1 = SetTimer(main_window, 0x1f, (unsigned int)DAT_005b03dc, (TIMERPROC)0x0);
    if (UVar1 == 0) {
        LoadStringA(app_instance, 0x2301, &text_buffer, 0xff);
        text_3 = (int)&text_buffer;
        show_message(main_window, text_3, s_FLI_Play_0071b1dc, 0);
        stop_movie(1);
        return 0;
    }
    else {
        return 1;
    }
}
