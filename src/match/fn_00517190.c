// MATCH: exact
// Oracle function at virtual address 0x00517190.

#include "window.h"
#include "control.h"

extern unsigned char DAT_0054df40;
extern unsigned int DAT_0061b250;
extern unsigned int DAT_0061b258;
extern unsigned int DAT_00647488;
extern unsigned char DAT_006510d0;
extern short race_view_on;
extern unsigned char DAT_0066dea0;
extern unsigned short race_flags;
extern unsigned int DAT_00695f00;
extern unsigned int main_window;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
extern unsigned char DAT_0071bfc8;
extern char s_tv_set_pcx_0071bfcc[];
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int FUN_0040faa0(unsigned int param_1);
int load_backdrop(char *param_1, unsigned int param_2);
int stop_race_clock(void);
int FUN_004b38b0(void);
int hide_windows(void);
int store_window(int param_1, unsigned int param_2);
int draw_pit_stops_page(void);
unsigned int FUN_00517340(void);
int draw_tv_report_panel(void);
int tv_report_panel_action(void);
int FUN_00518580(void);
unsigned int FUN_00520e50(void);
int FUN_00520e70(void);

void show_tv_report_panel(void)
{
    struct {
        int dispatch;
        int dead_low;
        int dead_high;
    } f;

    f.dead_low = -1;
    f.dead_high = -1;
    if (((race_flags & 8) != 0) || (FUN_00520e50() == 0) || (race_view_on == 0)) goto function_done;
    if (((int)DAT_00695f00 == (int)draw_pit_stops_page) || (windows[0].page_draw == (int)draw_pit_stops_page)) goto function_done;
    FUN_00518580();
    FUN_00520e70();
    stop_race_clock();
    DAT_0054df40 = 0;
    hide_windows();
    DAT_006510d0 = DAT_0066dea0;
    DAT_00647488 = 0;
    open_panel(&DAT_0071bfc8, 0, 0, 1, (void *)draw_tv_report_panel, (void *)tv_report_panel_action);
    panel_flags = panel_flags | 0x20;
    add_panel_hotspot(0, 0, 0, 0x280, 0x1cc);
    panel_controls[panel_control_count - 1].key = 0x400d;
    add_panel_hotspot(0, 0, 0, 0x280, 0x1cc);
    panel_controls[panel_control_count - 1].key = 0x4020;
    store_window(0, main_window);
    show_panel(0);
    f.dispatch = DAT_006510d0;
    goto dispatch_test;
dispatch_dead0:
    goto function_done;
dispatch_body:
    FUN_004b38b0();
    DAT_0061b250 = 0;
    DAT_0061b258 = 0;
    FUN_0040faa0(1);
    load_backdrop(s_tv_set_pcx_0071bfcc, 0x20);
    if (FUN_00517340() == 0) {
        tv_report_panel_action();
    }
    goto function_done;
dispatch_dead1:
    goto function_done;
dispatch_test:
    if (f.dispatch != 0x14) goto dispatch_body;
function_done:
    ;
}
