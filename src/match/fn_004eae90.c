// MATCH: exact
// Oracle function at virtual address 0x004eae90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern unsigned int network_mode;
extern char roll_row;
extern int roll_y;
extern short page_context;
extern int graphics_buffer;
extern int scratch_buffer;
extern char DAT_0071b140;
extern int DAT_0071be7c;
extern char s_dumgame_pcx_0071b144[];
extern char s_redbloks_edy_0071b130[];
extern char s_resulcar_edy_0071b120[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int start_page_timer(unsigned int param_1, unsigned int param_2);
int load_backdrop(char *param_1, unsigned int param_2);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int fade_to_black(code *param_1);
int draw_results_roll_page(void);
int results_roll_page_action(void);
int FUN_004eb040(void);
int FUN_004eb3f0(void);

void show_results_roll_page(void)
{
    roll_row = 0;
    DAT_0071be7c = 2;
    roll_y = 0x15e;
    if (network_mode != 0) {
        fade_to_black(no_key_action);
    }
    load_file(s_resulcar_edy_0071b120, graphics_buffer, 62000);
    load_file(s_redbloks_edy_0071b130, scratch_buffer, 0x6e9a);
    open_page(draw_results_roll_page, results_roll_page_action, no_key_action);
    add_control(2, &DAT_0071b140, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
    if (network_mode != 0) {
        start_page_timer(FUN_004eb040, 1);
        FUN_004eb040();
    }
    else {
        start_page_timer(FUN_004eb3f0, 0xf);
    }
    if (network_mode != 0) {
        load_backdrop(s_dumgame_pcx_0071b144, 0x104);
    }
}
