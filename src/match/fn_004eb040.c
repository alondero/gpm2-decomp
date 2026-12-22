// MATCH: exact
// Oracle function at virtual address 0x004eb040.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "result.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern unsigned char DAT_005b0ae0;
extern unsigned char DAT_005b0af0;
extern int DAT_005b0b04;
extern unsigned char DAT_00645dda;
extern short finisher_count;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern unsigned int DAT_0071be7c;
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00411bf0(unsigned char *param_1);
int restore_screen(void);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int control_under_mouse(void);
char * last_name(char *param_1);
int strcpy();

void FUN_004eb040(void)
{
    struct frame {
        int footer2;
        int footer1;
        int index;
        char *name;
        int width;
        int record;
        int counter;
        int y;
        char text[52];
        int participant;
    } f;

    f.y = DAT_005b0b04;
    f.index = (int)(unsigned char)DAT_005b0ae0;
    DAT_0071be7c++;
    if ((int)DAT_0071be7c < 3) {
        goto function_done;
    counter_dead_jump:
        goto counter_reset_done;
    }
    DAT_0071be7c = 0;
counter_reset_done:
    restore_screen();
    if (0x1a < DAT_00645dda) {
        DAT_00645dda = 0x1a;
    }
    DAT_00645dda = (finisher_count * 1) < (int)(unsigned int)DAT_00645dda ? (finisher_count * 1) : (int)(unsigned int)DAT_00645dda;
    if ((int)(unsigned char)DAT_00645dda == f.index) {
        DAT_005b0ae0 = 0;
        f.index = (int)(unsigned char)DAT_005b0ae0;
    }
    f.y = 0x46;
    for (f.counter = 0; f.counter < 8; f.counter = f.counter + 1) {
        if ((int)(unsigned char)DAT_00645dda > f.index) {
            f.participant = (int)race_results[f.index].driver;
            f.record = (int)race_results[f.index].team;
            if (race_results[f.index].team != -1) {
                f.participant = (int)race_results[f.index].driver;
                f.record = (int)race_results[f.index].team;
                f.name = last_name(driver_name(f.participant));
                draw_picture(f.index, 0x32, f.y - 3, 0x21, 0x21, scratch_buffer);
                draw_picture(teams[f.record].livery, 0x136, f.y, 0x80, 0x1e, graphics_buffer);
                f.y = f.y + 3;
                if (teams[f.record].control == 1) {
                    draw_aligned_text(f.name, 0x82, f.y, 0xe0, 0, 0);
                }
                else {
                    draw_aligned_text(f.name, 0x82, f.y, 0xdc, 0, 0);
                }
                draw_aligned_text(&team_names + (unsigned int)teams[f.record].name * 0x14, 0x1cc, f.y,
                    0xe0, 0, 0);
                f.y = f.y + 0x20;
                f.index = f.index + 1;
                DAT_005b0ae0++;
            }
            else {
                DAT_005b0ae0 = 0;
            }
        }
        else {
            DAT_005b0ae0 = 0;
        }
    }
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    strcpy(f.text, &DAT_005b0af0);
    FUN_00411bf0(f.text);
    LoadStringA(app_instance, 0x7d2, &text_buffer, 0xff);
    f.footer1 = (int)&text_buffer;
    f.width = draw_aligned_text(f.footer1, 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(f.text, f.width, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x7d2, &text_buffer, 0xff);
    f.footer2 = (int)&text_buffer;
    f.width = draw_aligned_text(f.footer2, 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(f.text, f.width, 0x19, 0xe0, 0, 0);
    show_area(0, 0, 0x280, 0x1e0);
function_done:
    ;
}
