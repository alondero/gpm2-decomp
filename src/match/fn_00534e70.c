// MATCH: exact
// Oracle function at virtual address 0x00534e70.

#include <windows.h>

extern char app_title[];
extern int app_instance;
extern char text_buffer[];
extern char DAT_0071c8f8[];
extern char DAT_0071c8fc[];
extern char DAT_0071c900[];
int show_dde_error();
int start_net_dde();

int share_dde_name(int handle, char *param_2, int param_3, int param_4)
{
    int zero_3;
    char buf_2[0x70];
    char *the_error2;
    char *this_error1;

    zero_3 = 0;
    lstrcpyA(buf_2, param_2);
    *(int *)(buf_2 + 0x41) = param_3;
    *(int *)(buf_2 + 0x45) = param_4;
    *(int *)(buf_2 + 0x49) = (int)DAT_0071c8f8;
    *(int *)(buf_2 + 0x4d) = 0;
    *(int *)(buf_2 + 0x51) = 0x17;
    *(int *)(buf_2 + 0x55) = (int)DAT_0071c8fc;
    *(int *)(buf_2 + 0x59) = 0;
    *(int *)(buf_2 + 0x5d) = 0x17;
    *(int *)(buf_2 + 0x61) = (int)DAT_0071c900;
    *(int *)(buf_2 + 0x65) = 0;
    *(int *)(buf_2 + 0x69) = 0;
    if (zero_3 != 0) {
        LoadStringA(app_instance, 0x3e8b, text_buffer, 0xff);
        the_error2 = text_buffer;
        show_dde_error(handle, the_error2, zero_3);
        return 0;
    }
    if (start_net_dde() == 0) {
        LoadStringA(app_instance, 0x3e8c, text_buffer, 0xff);
        this_error1 = text_buffer;
        MessageBoxA(handle, this_error1, app_title, 0);
        return 0;
    }
    return 1;
}
