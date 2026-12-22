// MATCH: exact
// Oracle function at virtual address 0x00536b90.

#include "network.h"

extern unsigned char computer_name[];
extern unsigned char text_buffer[];
extern int app_instance;
extern int DAT_0071cba0;
int strcmp();
int sprintf();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void list_machines(int handle)
{
    char buf_2[128];
    int result_2;
    int the_text;
    int i;

    SendDlgItemMessageA(handle, 0x3f4, 0x184, 0, 0);
    for (i = 0; i < 4; i++) {
        if (strcmp((char *)computer_name, (char *)(link_machines[i].name)) == 0) {
            continue;
        }
        if (link_machines[i].name[0] != 0) {
            LoadStringA(app_instance, 0x3e95, (char *)text_buffer, 0xff);
            the_text = (int)text_buffer;
            sprintf(buf_2, (int)&DAT_0071cba0, link_machines[i].name, the_text, link_machines[i].team_name);
            result_2 = SendDlgItemMessageA(handle, 0x3f4, 0x180, 0, (int)buf_2);
        }
    }
}
