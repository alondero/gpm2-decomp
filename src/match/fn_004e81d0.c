// MATCH: exact
// Oracle function at virtual address 0x004e81d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int (*DAT_005b42f4)();
extern unsigned char DAT_005bb142;
extern unsigned int DAT_005bb148;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int active_control;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int book_payment(unsigned int param_1, int param_2, int param_3);
unsigned char * money_text(unsigned int param_1);
int sprintf();

void news_flash_page_action(void)
{
    struct frame {
        char *title;
        char *format;
        char text[300];
    } f;

    if (active_control == 1) {
        if (DAT_005bb142 == ' ') {
            LoadStringA(app_instance, 7999, &text_buffer, 0xff);
            f.format = &text_buffer;
            sprintf(f.text, f.format, money_text(DAT_005bb148));
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            f.title = &title_buffer;
            show_message(main_window, f.text, f.title, 0);
            book_payment((int)player_team, 0x1b, DAT_005bb148);
        }
        (*DAT_005b42f4)();
    }
}
