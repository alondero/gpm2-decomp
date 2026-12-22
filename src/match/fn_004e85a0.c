// MATCH: exact
// Oracle function at virtual address 0x004e85a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short race_index;
extern unsigned char season_number;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
int close_panel(unsigned char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_race_results_page(void);

void FUN_004e85a0(void)
{
    struct {
        char *message;
        char *title;
    } local;

    if ((race_index == 0) && (season_number == 0)) {
        LoadStringA(app_instance, 0x1b96, &title_buffer, 0xff);
        local.title = &title_buffer;
        LoadStringA(app_instance, 0x1b95, &text_buffer, 0xff);
        local.message = &text_buffer;
        show_message(main_window, local.message, local.title, 0x30);
        return;
    }
    else {
        close_panel(4);
    }
    show_race_results_page();
}
