// MATCH: exact
// Oracle function at virtual address 0x004efe60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_006be76e;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
int sprintf();

int FUN_004efe60(int param_1, int param_2)
{
    struct {
        int address2;
        int address1;
        char text[200];
        unsigned int cost;
    } f;

    f.cost = *(short *)(&DAT_006be76e + param_2 * 0x24);
    f.cost = f.cost * 1000000;
    if (teams[param_1].cash >= f.cost) {
        return 1;
    }
    LoadStringA(app_instance, 0x2708, &text_buffer, 0xff);
    f.address1 = (int)&text_buffer;
    sprintf(f.text, f.address1, FUN_004a6370(f.cost));
    LoadStringA(app_instance, 0x2221, &text_buffer, 0xff);
    f.address2 = (int)&text_buffer;
    FUN_0044d760(main_window, f.text, f.address2, 0);
    return 0;
}
