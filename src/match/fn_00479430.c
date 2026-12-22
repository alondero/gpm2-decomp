// MATCH: exact
// Oracle function at virtual address 0x00479430.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char DAT_0067dc20;
extern unsigned char DAT_0067dc21;
extern unsigned char DAT_0067dc22;
extern unsigned char DAT_0067dc23;
extern unsigned char DAT_0067dc24;
extern unsigned int page_choice_2;
extern unsigned char DAT_006b2e42;
extern unsigned char DAT_006b2e46;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern int app_instance;
extern unsigned int pressed_key;
extern unsigned char DAT_00717f90;
extern unsigned char DAT_00717fe8;
extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
extern unsigned char DAT_007180f0;
extern unsigned char DAT_007184a8;
extern unsigned char DAT_007184ac;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int open_page(int a1, int a2, int a3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(int a1);
int add_icon_bar();
int FUN_00479850(void);
int draw_sponsor_zones_page(void);
int sponsor_zones_page_action(void);
unsigned int FUN_0047e350(int param_1, unsigned int param_2);
int show_advice_panel(int param_1);

void show_sponsor_zones_page(int param_1)
{
    struct frame {
        char *slot3;
        char *cache3;
        char *slot2;
        char *cache2;
        char *slot1;
        char *cache1;
        char *slot0;
        char *cache0;
        int iVar2;
        unsigned int local_18;
        int local_y;
        int local_10;
        int local_x;
        unsigned int uVar1;
    } f;

    f.local_18 = 0;
    f.local_10 = 0;
    if (param_1 == 0) {
        LoadStringA(app_instance, 0x18bb, &title_buffer, 0xff);
        f.cache0 = &title_buffer;
        LoadStringA(app_instance, 0x3b15, &text_buffer, 0xff);
        f.slot0 = &text_buffer;
        show_message(main_window, f.slot0, f.cache0, 0);
    }
    else {
        DAT_0067dc24 = 0;
        DAT_0067dc23 = DAT_0067dc24;
        DAT_0067dc22 = DAT_0067dc23;
        DAT_0067dc21 = DAT_0067dc22;
        DAT_0067dc20 = DAT_0067dc21;
        for (; (int)f.local_18 < 0x1a; f.local_18 = f.local_18 + 1) {
            if (FUN_0047e350((int)player_team, f.local_18, 0x10) == 1) {
                f.iVar2 = *(int *)(&DAT_006b2e42 + f.local_18 * 0x1a);
                f.uVar1 = *(unsigned int *)(&DAT_006b2e46 + f.local_18 * 0x1a);
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 2)) {
                    DAT_0067dc20 = 1;
                    f.local_18 = 0x1a;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 5)) {
                    DAT_0067dc21 = 1;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 100) / 0xf) {
                    DAT_0067dc22 = 1;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 10)) {
                    DAT_0067dc23 = 1;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 0x14)) {
                    DAT_0067dc24 = 1;
                }
            }
        }
        page_choice_2 = 0;
        open_page((void *)draw_sponsor_zones_page, (void *)sponsor_zones_page_action, (void *)FUN_00479850);
        add_control(99, &DAT_007184a8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        for (f.local_18 = 0; f.local_18 < 0x16; f.local_18 = f.local_18 + 1) {
            if (((&DAT_0067dc20)[*(int *)(&DAT_007180f0 + f.local_18 * 4)] == 1) &&
                (teams[player_team].sponsor[f.local_18] == 0xff)) {
                f.local_x = (*(int *)(&DAT_00718040 + f.local_18 * 4) >> 1) +
                    *(int *)(&DAT_00717f90 + f.local_18 * 4) - 10;
                f.local_y = (*(int *)(&DAT_00718098 + f.local_18 * 4) >> 1) +
                    *(int *)(&DAT_00717fe8 + f.local_18 * 4) - 10;
                add_control(f.local_18 + 0x14, &DAT_007184ac, f.local_x, f.local_y, 1, 0, 0, f.local_18 * 2 + 0x5d, 0x8000);
                f.local_10 = f.local_10 + 1;
            }
        }
        add_icon_bar();
        show_page(0);
        if (DAT_0067dc24 == 0) {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            f.cache1 = &title_buffer;
            LoadStringA(app_instance, 0x1fa9, &text_buffer, 0xff);
            f.slot1 = &text_buffer;
            show_message(main_window, f.slot1, f.cache1, 0);
        }
        else if (f.local_10 == 0) {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            f.cache2 = &title_buffer;
            LoadStringA(app_instance, 0x2390, &text_buffer, 0xff);
            f.slot2 = &text_buffer;
            show_message(main_window, f.slot2, f.cache2, 0);
        }
        else {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            f.cache3 = &title_buffer;
            LoadStringA(app_instance, 0x1faa, &text_buffer, 0xff);
            f.slot3 = &text_buffer;
            show_message(main_window, f.slot3, f.cache3, 0);
        }
        show_advice_panel(0x22);
        pressed_key = 0;
    }
}
