// MATCH: exact
// Oracle function at virtual address 0x00425900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006b7584;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned char DAT_00705cf0;
extern unsigned char DAT_00715f24;
extern unsigned char DAT_00715f28;
extern char s_handfont_edy_00715f04[];
extern char s_lettbutt_edy_00715f14[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int draw_illegal_car_letter_page(void);
int illegal_car_letter_page_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);

void show_illegal_car_letter_page(int param_1)
{
    control_pictures = page_button_pictures;
    load_file(s_handfont_edy_00715f04, &DAT_00705cf0, 0xe000);
    load_file(s_lettbutt_edy_00715f14, control_pictures, 0x6000);
    DAT_006b7584 = param_1;
    open_page(draw_illegal_car_letter_page, illegal_car_letter_page_action, no_key_action);
    add_control(0, &DAT_00715f24, 0x23a, 0x199, 2, 0x400d, 1, 3, 0);
    if (param_1 == 10) {
        add_control(0, &DAT_00715f28, 500, 0x199, 2, 0x72, 1, 1, 0);
    }
    show_page(0);
}
