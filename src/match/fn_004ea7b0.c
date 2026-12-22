// MATCH: exact
// Oracle function at virtual address 0x004ea7b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned int page_choice_1;
extern unsigned char season_number;
extern int control_pictures;
extern int page_button_pictures;
extern int control_count;
extern char DAT_0071b0f8;
extern char DAT_0071b0fc;
extern char DAT_0071b100;
extern char DAT_0071b104;
extern char s_records_edy_0071b0ec[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int add_icon_bar(void);
int draw_past_winners_page(void);
int past_winners_page_action(void);

void show_past_winners_page(void)
{
    control_pictures = page_button_pictures;
    load_file(s_records_edy_0071b0ec, control_pictures + 0x3de0, 0x14a0);
    page_choice_1 = 0;
    open_page(draw_past_winners_page, past_winners_page_action, no_key_action);
    add_control(0, &DAT_0071b0f8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071b0fc, 0x23a, 0x167, 0, 0x72, 0, 7, 0);
    if (season_number >= 0x10) {
        add_control(0, &DAT_0071b100, 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(0, &DAT_0071b104, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        dim_control(control_count - 1, 0);
    }
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
