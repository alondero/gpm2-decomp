// MATCH: exact
// Oracle function at virtual address 0x004498b0.

#include "driver.h"

extern char DAT_0069c860;
extern int DAT_0069c998;
extern int mouse_y;
extern int DAT_00713cf0;
extern int panel_control;
int FUN_00406e20(unsigned char param_1);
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
        FUN_00406e20(4);
        FUN_0043cf50();
        break;
    default:
        if (iVar1 < 0xd) {
            DAT_0069c998 = find_driver(iVar1, panel_control - 1);
            if (DAT_0069c998 != 0) {
                DAT_0069c998--;
                memcpy(DAT_00713cf0, &drivers[DAT_0069c998], 0xae);
                strcpy(&DAT_0069c860, (char *)driver_name(DAT_0069c998));
                FUN_00406e20(4);
                FUN_0043e580();
            }
        }
        break;
    }
}
