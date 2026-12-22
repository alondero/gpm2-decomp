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
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_bank_loans_page(void);
int bank_loans_page_action(void);
int show_advice_panel(int param_1);

void show_bank_loans_page(void)
{
    char *pp;
    char *mm;

    control_pictures = page_button_pictures;
    load_file(s_okadvice_edy_00717d8c, control_pictures, 0x2940);
    open_page(draw_bank_loans_page, bank_loans_page_action, ignore_key);
    add_control(0, &DAT_00717d9c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    LoadStringA(app_instance, 0x17c1, &text_buffer, 0xff);
    pp = &text_buffer;
    add_control(0x14, pp, 0x9c, 0xf1, 3, 0x72, 1, 0, 0);
    LoadStringA(app_instance, 0x17c2, &text_buffer, 0xff);
    mm = &text_buffer;
    add_control(0, mm, 0x2b, 0xf1, 3, 0x62, 1, 0, 0);
    add_icon_bar();
    show_page(0);
    if ((game_options & 8) != 0) {
        show_advice_panel(0x15);
    }
}
