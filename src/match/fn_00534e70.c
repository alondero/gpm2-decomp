// MATCH: exact
// Oracle function at virtual address 0x00534e70.

#include <windows.h>

extern char app_title[];
extern int app_instance;
extern char text_buffer[];
extern char dde_share_password_1[];
extern char dde_share_password_2[];
extern char dde_share_item[];
int show_dde_error();
int start_net_dde();

int share_dde_name(int handle, char *share_name, int application, int topic)
{
    int zero_3;
    char buf_2[0x70];
    char *the_error2;
    char *this_error1;

    zero_3 = 0;
    lstrcpyA(buf_2, share_name);
    *(int *)(buf_2 + 0x41) = application;
    *(int *)(buf_2 + 0x45) = topic;
    *(int *)(buf_2 + 0x49) = (int)dde_share_password_1;
    *(int *)(buf_2 + 0x4d) = 0;
    *(int *)(buf_2 + 0x51) = 0x17;
    *(int *)(buf_2 + 0x55) = (int)dde_share_password_2;
    *(int *)(buf_2 + 0x59) = 0;
    *(int *)(buf_2 + 0x5d) = 0x17;
    *(int *)(buf_2 + 0x61) = (int)dde_share_item;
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
