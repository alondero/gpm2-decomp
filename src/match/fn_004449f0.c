// MATCH: exact
// Oracle function at virtual address 0x004449f0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_0069c880;
extern unsigned char DAT_0069c882;
extern unsigned char DAT_0069c910;
extern unsigned int page_choice_1;
extern unsigned char DAT_006b4700;
extern unsigned char DAT_006b4710;
extern unsigned char DAT_006b472c;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int main_window;
extern unsigned int window_handle;
extern unsigned char DAT_00717268;
extern unsigned char DAT_0071726c;
extern unsigned char DAT_00717270;
extern unsigned char DAT_00717274;
extern unsigned char DAT_00717278;
extern unsigned char DAT_0071727c;
extern unsigned char DAT_00717280;
extern unsigned char DAT_00717284;
extern char s_cfgmain_edy_0071725c[];
extern char s_general_edy_00717250[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_main_picture_page(void);
int FUN_00444d80(void);
int main_picture_page_action(void);
int FUN_00444df0(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int FUN_0044e980(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int disable_control(int control);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int store_window(int window, unsigned int handle);
int strcpy();

void show_main_picture_page(void)
{
    struct {
        RECT rect;
        int i;
        int place;
        int local_10;
        int local_c;
        int local_8;
    } frame;

    for (frame.i = 0; frame.i < 0xb; frame.i = frame.i + 1) {
        *(unsigned short *)(&DAT_0069c880 + frame.i * 4) = *(unsigned short *)(&DAT_006b4710 + frame.i * 2);
        *(unsigned short *)(&DAT_0069c882 + frame.i * 4) = *(unsigned short *)(&DAT_006b472c + frame.i * 2);
    }
    strcpy(&DAT_0069c910, &DAT_006b4700);
    control_pictures = page_button_pictures;
    load_file(s_general_edy_00717250, control_pictures, 0x14a0);
    load_file(s_cfgmain_edy_0071725c, control_pictures + 0x14a0, 0xce40);
    open_page(draw_main_picture_page, main_picture_page_action, no_key_action);
    FUN_0044e980(0, 0, 0xf, 0x280, 0x1cc);
    show_page(0);
    store_window(0, main_window);
    GetWindowRect(GetDesktopWindow(), &frame.rect);
    if (0x280 < frame.rect.right) {
        GetWindowRect(main_window, &frame.rect);
        frame.local_10 = frame.rect.bottom + 2;
        frame.place = ((frame.rect.right - frame.rect.left) - 0x23a >> 1) + frame.rect.left;
    }
    else {
        frame.local_10 = 0;
        frame.place = frame.local_10;
    }
    frame.local_c = 0x232;
    frame.local_8 = 0x35;
    if (open_window(10, &frame.place, 0, 0xd4, FUN_00444d80, FUN_00444df0, no_key_action) != 0) {
        disable_control(0);
        add_control(0, &DAT_00717268, 5, 5, 0, 0x20, 0, 0xd, 0x81);
        add_control(0, &DAT_0071726c, 0x4b, 5, 0, 0x31, 0, 3, 0x81);
        add_control(0, &DAT_00717270, 0x91, 5, 0, 0x32, 0, 5, 0x81);
        add_control(0, &DAT_00717274, 0xd7, 5, 0, 0x33, 0, 7, 0x81);
        add_control(0, &DAT_00717278, 0x11d, 5, 0, 0x34, 0, 9, 0x81);
        add_control(0, &DAT_0071727c, 0x163, 5, 0, 0x35, 0, 0xb, 0x81);
        add_control(0, &DAT_00717280, 0x1ef, 5, 0, 0x400d, 0, 1, 0x81);
        add_control(0, &DAT_00717284, 0x1a9, 5, 0, 0x401b, 0, 0xf, 0x81);
    }
    show_page(0);
    store_window(1, window_handle);
    SetWindowPos(window_handle, (HWND)0xffffffff, 0, 0, 0, 0, 0xb);
    page_choice_1 = 0xffffffff;
}
