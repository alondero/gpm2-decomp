// MATCH: exact
// Oracle function at virtual address 0x004498b0.

#include "driver.h"

extern char DAT_0069c860;
extern int page_choice_2;
extern int mouse_y;
extern int scratch_buffer;
extern int panel_control;
int close_panel(unsigned char param_1);
unsigned char * driver_name(int param_1);
int FUN_0043cf50(void);
int FUN_0043e580(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int memcpy();
int strcpy();

void FUN_004498b0(void)
{
    int iVar1;

    iVar1 = mouse_y - 0x5f >> 4;
    switch (panel_control) {
    case 0:
        close_panel(4);
        FUN_0043cf50();
        break;
    default:
        if (iVar1 < 0xd) {
            page_choice_2 = find_driver(iVar1, panel_control - 1);
            if (page_choice_2 != 0) {
                page_choice_2--;
                memcpy(scratch_buffer, &drivers[page_choice_2], 0xae);
                strcpy(&DAT_0069c860, (char *)driver_name(page_choice_2));
                close_panel(4);
                FUN_0043e580();
            }
        }
        break;
    }
}
