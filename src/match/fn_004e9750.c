// MATCH: exact
// Oracle function at virtual address 0x004e9750.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int graphics_buffer;
extern char DAT_0071b08c;
extern char s_resulcar_edy_0071b07c[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int championship_page_action(void);
int draw_constructors_championship_page(void);

void show_constructors_championship_page(void)
{
    load_file(s_resulcar_edy_0071b07c, graphics_buffer, 0xd4f8);
    open_page(draw_constructors_championship_page, championship_page_action, no_key_action);
    add_control(2, &DAT_0071b08c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
