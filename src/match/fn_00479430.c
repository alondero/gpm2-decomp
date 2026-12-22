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
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(int flags);
int add_icon_bar();
int FUN_00479850(void);
int draw_sponsor_zones_page(void);
int sponsor_zones_page_action(void);
unsigned int FUN_0047e350(int team, unsigned int param_2);
int show_advice_panel(int advice);

void show_sponsor_zones_page(int param_1)
{
    struct frame {
        char *slot3;
        char *title;
        char *slot2;
        char *title_2;
        char *slot1;
        char *title_3;
        char *slot0;
        char *title_4;
        int iVar2;
        unsigned int i;
        int local_y;
        int count;
        int local_x;
        unsigned int uVar1;
    } f;

    f.i = 0;
    f.count = 0;
    if (param_1 == 0) {
        LoadStringA(app_instance, 0x18bb, &title_buffer, 0xff);
        f.title_4 = &title_buffer;
        LoadStringA(app_instance, 0x3b15, &text_buffer, 0xff);
        f.slot0 = &text_buffer;
        show_message(main_window, f.slot0, f.title_4, 0);
    }
    else {
        DAT_0067dc24 = 0;
        DAT_0067dc23 = DAT_0067dc24;
        DAT_0067dc22 = DAT_0067dc23;
        DAT_0067dc21 = DAT_0067dc22;
        DAT_0067dc20 = DAT_0067dc21;
        for (; (int)f.i < 0x1a; f.i = f.i + 1) {
            if (FUN_0047e350((int)player_team, f.i, 0x10) == 1) {
                f.iVar2 = *(int *)(&DAT_006b2e42 + f.i * 0x1a);
                f.uVar1 = *(unsigned int *)(&DAT_006b2e46 + f.i * 0x1a);
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 2)) {
                    DAT_0067dc20 = 1;
                    f.i = 0x1a;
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
        for (f.i = 0; f.i < 0x16; f.i = f.i + 1) {
            if (((&DAT_0067dc20)[*(int *)(&DAT_007180f0 + f.i * 4)] == 1) &&
                (teams[player_team].sponsor[f.i] == 0xff)) {
                f.local_x = (*(int *)(&DAT_00718040 + f.i * 4) >> 1) +
                    *(int *)(&DAT_00717f90 + f.i * 4) - 10;
                f.local_y = (*(int *)(&DAT_00718098 + f.i * 4) >> 1) +
                    *(int *)(&DAT_00717fe8 + f.i * 4) - 10;
                add_control(f.i + 0x14, &DAT_007184ac, f.local_x, f.local_y, 1, 0, 0, f.i * 2 + 0x5d, 0x8000);
                f.count = f.count + 1;
            }
        }
        add_icon_bar();
        show_page(0);
        if (DAT_0067dc24 == 0) {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            f.title_3 = &title_buffer;
            LoadStringA(app_instance, 0x1fa9, &text_buffer, 0xff);
            f.slot1 = &text_buffer;
            show_message(main_window, f.slot1, f.title_3, 0);
        }
        else if (f.count == 0) {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            f.title_2 = &title_buffer;
            LoadStringA(app_instance, 0x2390, &text_buffer, 0xff);
            f.slot2 = &text_buffer;
            show_message(main_window, f.slot2, f.title_2, 0);
        }
        else {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            f.title = &title_buffer;
            LoadStringA(app_instance, 0x1faa, &text_buffer, 0xff);
            f.slot3 = &text_buffer;
            show_message(main_window, f.slot3, f.title, 0);
        }
        show_advice_panel(0x22);
        pressed_key = 0;
    }
}
