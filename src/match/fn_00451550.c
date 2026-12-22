// MATCH: exact
// Oracle function at virtual address 0x00451550.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned int DAT_00692f64;
extern unsigned int DAT_00692f68;
extern unsigned int DAT_00695f0c;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int active_control;
extern unsigned int DAT_00717614;
int text_width(int text, unsigned int font);
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void hide_control_label(void)
{
    int iVar1;
    int text_6;
    char text [100];

    if (DAT_00717614 == 1) {
        LoadStringA(app_instance, DAT_00695f0c + 0x2580, &text_buffer, 0xff);
        text_6 = (int)&text_buffer;
        strcpy(text, text_6);
        iVar1 = text_width(text, 0) + 10;
        save_or_restore_area(DAT_00692f64, DAT_00692f68 + 0x14, iVar1 + 2, 0x1e, 2);
        DAT_00717614 = 0;
        show_area(DAT_00692f64, DAT_00692f68 + 0x14, iVar1 + 2, 0x14);
        active_control = 9999;
    }
    KillTimer(main_window, 0xc);
}
