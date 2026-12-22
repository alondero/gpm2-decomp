// MATCH: exact
// Oracle function at virtual address 0x00428a40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"
#include "team.h"

extern unsigned int DAT_0069c920;
extern int page_choice_1;
extern int page_choice_3;
extern char team_names;
extern unsigned char DAT_0069eee4;
extern int DAT_006b7414;
extern int DAT_006b7424;
extern unsigned int DAT_006b7568;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern int page_subject;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern char DAT_00715f3c;
extern char DAT_00715f40;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
int FUN_004290b0(int param_1);
int FUN_00429720(int param_1);
unsigned int FUN_0042b270(unsigned int param_1, unsigned int param_2);
int driver_is_known(int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
char * trim_name(char *param_1, char *param_2);
char *money_text(int param_1);
char *prefixed_money_text(int param_1, int param_2);
int sprintf();

void FUN_00428a40(void)
{
    struct {
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int iVar1;
        char local_194[80];
        unsigned int local_144;
        int local_140;
        int local_13c;
        int local_138;
        char local_134[300];
        unsigned int local_8;
    } f;

    f.local_13c = 0x54;
    f.local_138 = panel_x + 0x19;
    text_colour = 0xb;
    if (staff_kind == 8) {
        f.local_144 = (unsigned int)drivers[DAT_006b7568].team;
        f.local_8 = (unsigned int)drivers[DAT_006b7568].seat;
        f.local_140 = FUN_0042b270(f.local_144, f.local_8);
        if (page_subject == 0xe) {
            if (driver_is_known(page_choice_1) != 0) {
                f.local_13c = f.local_13c + 0x10;
                LoadStringA(app_instance, 0x3bb2, &text_buffer, 0xff);
                f.slot0 = &text_buffer;
                draw_text(f.slot0, f.local_138, f.local_13c, 0);
            }
            else {
                f.local_13c = f.local_13c + 0x10;
                LoadStringA(app_instance, 0x220c, &text_buffer, 0xff);
                f.slot1 = &text_buffer;
                draw_text(f.slot1, f.local_138, f.local_13c, 0);
            }
            if (DAT_006b7414 != 0) {
                trim_name(DAT_0069c920, f.local_194);
                LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
                f.slot2 = &text_buffer;
                sprintf(f.local_134, f.slot2, prefixed_money_text(&DAT_00715f3c, DAT_006b7414), f.local_194);
                f.local_13c = f.local_13c + 0x10;
                draw_text(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x10;
                f.local_13c = f.local_13c + 0x10;
                LoadStringA(app_instance, 0x1fec, &text_buffer, 0xff);
                f.slot3 = &text_buffer;
                draw_text(f.slot3, f.local_138, f.local_13c, 0);
                if (f.local_140 != 0) {
                    LoadStringA(app_instance, 0x1fe0, &text_buffer, 0xff);
                    f.slot4 = &text_buffer;
                    sprintf(f.local_134, f.slot4, f.local_194,
                        driver_name((&DAT_0069eee4)[(page_choice_3 + 4 + 0x40000000 - 0x40000000) * 0x34 + f.local_144 * 0xe78]),
                        money_text(f.local_140));
                    f.local_13c = f.local_13c + 0x10;
                    draw_text(f.local_134, f.local_138, f.local_13c, 0);
                }
            }
        }
        else {
            f.iVar1 = find_driver((int)player_team, page_choice_3) - 1;
            if (FUN_00429720(DAT_006b7424) == 0) {
                LoadStringA(app_instance, 0x3b8a, &text_buffer, 0xff);
                f.slot5 = &text_buffer;
                sprintf(f.local_134, f.slot5,
                    driver_name(page_choice_1),
                    &team_names +
                    (unsigned int)teams[(unsigned int)drivers[page_choice_1].team].name
                    * 0x14,
                    driver_name(page_choice_1));
                draw_text(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x10;
                return;
                goto join;
            }
            if ((FUN_004290b0(f.iVar1) == 0) || (f.iVar1 < 0)) {
                LoadStringA(app_instance, 0x1fea, &text_buffer, 0xff);
                f.slot6 = &text_buffer;
                draw_text(f.slot6, f.local_138, f.local_13c, 0);
            }
            else {
                LoadStringA(app_instance, 0x2782, &text_buffer, 0xff);
                f.slot7 = &text_buffer;
                sprintf(f.local_134, f.slot7,
                    driver_name(page_choice_1),
                    (unsigned int)drivers[f.iVar1].contract_races_left);
                draw_text(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x10;
            }
        join:
            f.local_13c = f.local_13c + 0x20;
            if (DAT_006b7414 != 0) {
                LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
                f.slot8 = &text_buffer;
                sprintf(f.local_134, f.slot8, prefixed_money_text(&DAT_00715f40, DAT_006b7414), DAT_0069c920);
                draw_text(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x20;
            }
            if (f.local_140 != 0) {
                LoadStringA(app_instance, 0x1fe0, &text_buffer, 0xff);
                f.slot9 = &text_buffer;
                sprintf(f.local_134, f.slot9, f.local_194,
                    driver_name((&DAT_0069eee4)[(page_choice_3 + 4 + 0x40000000 - 0x40000000) * 0x34 + f.local_144 * 0xe78]),
                    money_text(f.local_140));
                f.local_13c = f.local_13c + 0x10;
                draw_text(f.local_134, f.local_138, f.local_13c, 0);
            }
        }
    }
}
