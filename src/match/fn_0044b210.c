// MATCH: exact
// Oracle function at virtual address 0x0044b210.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0054e6c0;
extern unsigned int DAT_006973dc;
extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_flags;
extern unsigned char DAT_00717458;
extern unsigned char DAT_0071745c;
extern unsigned char DAT_00717460;
extern char s_callcanc_edy_00717448[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot_key(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
char FUN_0044b3c0();
int draw_link_play_panel(void);
int link_play_panel_action(void);
unsigned int FUN_00504ca0(void);
int __stdcall DirectPlayEnumerateA_0053a048(int param_1, int param_2);

void show_link_play_panel(void)
{
    struct {
        int cache;
        int zero;
        int saved_be744;
        int center;
        int saved_e8eec;
    } f;

    f.zero = 0;
    FUN_00504ca0();
    page_choice_1 = DAT_0054e6c0;
    control_pictures = page_button_pictures;
    load_file(s_callcanc_edy_00717448, control_pictures, 0x5280);
    LoadStringA(app_instance, 15000, &text_buffer, 0xff);
    f.cache = (int)&text_buffer;
    open_panel(f.cache, 0x120, 0xe0, 0, draw_link_play_panel, link_play_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    f.center = (panel_width - 0xa0) >> 1;
    f.saved_e8eec = panel_x;
    f.saved_be744 = panel_y;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_control(0, &DAT_00717458, 0x23a, 0x199, 2, 0x401b, 1, 7, 0);
    add_panel_control(0, &DAT_0071745c, 500, 0x199, 2, 0x32, 0, 3, 0);
    add_panel_control(0, &DAT_00717460, 0x1ae, 0x199, 2, 0x31, 0, 5, 0);
    panel_x = f.saved_e8eec;
    panel_y = f.saved_be744;
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    DAT_006973dc = 0;
    DirectPlayEnumerateA_0053a048((int)FUN_0044b3c0, 0);
    show_panel(0);
}
