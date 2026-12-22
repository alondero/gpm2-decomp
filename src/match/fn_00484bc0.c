// MATCH: exact
// Oracle function at virtual address 0x00484bc0.

#include "window.h"
#include "car.h"

extern unsigned char page_text;
extern unsigned int DAT_00695f00;
extern char ui_mode;
extern unsigned char DAT_00718880;
int draw_control(int param_1, unsigned int param_2);
int find_control(int param_1);
int disable_control(int param_1);
int enable_control(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);
int draw_race_page(void);
unsigned int car_is_running(int param_1);
int sprintf();

void FUN_00484bc0(int param_1)
{
    struct {
        int local_10;
        int iVar1;
        unsigned int uVar2;
    } s;

    s.local_10 = 0;
    if ((ui_mode == 0xb) && (DAT_00695f00 == (unsigned int)draw_race_page) && (windows[0].page_draw == (unsigned int)draw_race_page)){
        goto body;
    }
    goto end;
body:
    for (; s.local_10 < 4; s.local_10 = s.local_10 + 1) {
        s.iVar1 = find_control(s.local_10 + 0x37);
        s.uVar2 = find_control(s.local_10 + 0x50);
        sprintf(&page_text + s.iVar1 * 0x32, (char *)&DAT_00718880, (unsigned int)cars[param_1].pit_lap[s.local_10 | 0]);
        if ((car_is_running(param_1) == 0) || (8 <= (int)(unsigned int)cars[param_1].status)) {
            disable_control(s.uVar2);
            disable_control(s.iVar1);
            FUN_00451620(s.iVar1, 0);
        }
        else {
            if (cars[param_1].pit_lap[s.local_10 | 0] == 0xff) {
                enable_control(s.uVar2, 0);
                disable_control(s.iVar1);
                FUN_00451620(s.iVar1, 0);
            }
            else {
                disable_control(s.uVar2);
                enable_control(s.iVar1, 0);
                draw_control(s.iVar1, 4);
            }
        }
    }
end:;
}
