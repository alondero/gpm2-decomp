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
int text_width(int param_1, unsigned int param_2);
int FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_00451550(void)
{
    int iVar1;
    int ff;
    char local_68 [100];

    if (DAT_00717614 == 1) {
        LoadStringA(app_instance, DAT_00695f0c + 0x2580, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        strcpy(local_68, ff);
        iVar1 = text_width(local_68, 0) + 10;
        FUN_004082b0(DAT_00692f64, DAT_00692f68 + 0x14, iVar1 + 2, 0x1e, 2);
        DAT_00717614 = 0;
        show_area(DAT_00692f64, DAT_00692f68 + 0x14, iVar1 + 2, 0x14);
        active_control = 9999;
    }
    KillTimer(main_window, 0xc);
}
