// MATCH: exact
// Oracle function at virtual address 0x00473290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short game_options;
extern unsigned char text_buffer;
extern unsigned int control_pictures;
extern int page_button_pictures;
extern int app_instance;
extern unsigned char DAT_00717d9c;
extern char s_okadvice_edy_00717d8c[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_bank_loans_page(void);
int bank_loans_page_action(void);
int show_advice_panel(int advice);

void show_bank_loans_page(void)
{
    char *the_label;
    char *label;

    control_pictures = page_button_pictures;
    load_file(s_okadvice_edy_00717d8c, control_pictures, 0x2940);
    open_page(draw_bank_loans_page, bank_loans_page_action, ignore_key);
    add_control(0, &DAT_00717d9c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    LoadStringA(app_instance, 0x17c1, &text_buffer, 0xff);
    the_label = &text_buffer;
    add_control(0x14, the_label, 0x9c, 0xf1, 3, 0x72, 1, 0, 0);
    LoadStringA(app_instance, 0x17c2, &text_buffer, 0xff);
    label = &text_buffer;
    add_control(0, label, 0x2b, 0xf1, 3, 0x62, 1, 0, 0);
    add_icon_bar();
    show_page(0);
    if ((game_options & 8) != 0) {
        show_advice_panel(0x15);
    }
}
