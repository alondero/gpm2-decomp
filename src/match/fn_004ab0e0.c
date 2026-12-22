// MATCH: exact
// Oracle function at virtual address 0x004ab0e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"
#include "team.h"

extern int network_mode;
extern short DAT_0061b262;
extern char DAT_0067db2a;
extern short DAT_006b1ca2;
extern short DAT_006b1cac;
extern char text_buffer;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern short _DAT_0064604c;
extern short _DAT_006b1ca8;
extern short _DAT_006b1caa;
unsigned char * driver_name(int param_1);
int enable_control(int param_1, int param_2);
int FUN_004ab2b0(void);
HCURSOR set_cursor(LPCSTR param_1);
int FUN_00523150(void);
unsigned int FUN_0052fb30(int param_1, UINT param_2);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_004ab0e0(void)
{
    struct {
        char *caption;
        char *format;
        char text[200];
        int index;
    } local;

    enable_control(1, 1);
    set_cursor(0x7f00);
    DAT_0061b262 = 5;
    if (network_mode == 0) {
        FUN_00523150();
    }
    FUN_004ab2b0();
    if (_DAT_0064604c != 0) {
        LoadStringA(app_instance, 0x3b10, &text_buffer, 0xff);
        local.format = (char *)&text_buffer;
        sprintf(local.text, local.format, driver_name((int)DAT_006b1ca2),
            (int)_DAT_006b1ca8, (int)_DAT_006b1caa, (int)DAT_006b1cac);
        DAT_0067db2a = 0;
        if (!((network_mode == 0) || ((network_mode != 99) && (network_mode != 1)))) {
        }
        else {
            LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
            local.caption = (char *)&title_buffer;
            FUN_00531b00(main_window, local.text, local.caption, 0);
        }
    }
    for (local.index = 0; local.index < 0x27; local.index = local.index + 1) {
        if ((cars[local.index].status < 8) &&
            (teams[cars[local.index].team].control == 1)) {
            FUN_0052fb30(local.index, 0x3b9a);
        }
    }
}
