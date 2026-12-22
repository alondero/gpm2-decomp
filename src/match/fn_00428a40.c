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
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int FUN_004290b0(int driver);
int FUN_00429720(int driver);
unsigned int FUN_0042b270(unsigned int team, unsigned int role);
int driver_is_known(int driver);
int find_driver(unsigned int team, unsigned int seat);
char * trim_name(char *name, char *trimmed);
char *money_text(int amount);
char *prefixed_money_text(int prefix, int amount);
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
        int driver;
        char trimmed[80];
        unsigned int team;
        int amount;
        int y;
        int x;
        char text[300];
        unsigned int seat;
    } f;

    f.y = 0x54;
    f.x = panel_x + 0x19;
    text_colour = 0xb;
    if (staff_kind == 8) {
        f.team = (unsigned int)drivers[DAT_006b7568].team;
        f.seat = (unsigned int)drivers[DAT_006b7568].seat;
        f.amount = FUN_0042b270(f.team, f.seat);
        if (page_subject == 0xe) {
            if (driver_is_known(page_choice_1) != 0) {
                f.y = f.y + 0x10;
                LoadStringA(app_instance, 0x3bb2, &text_buffer, 0xff);
                f.slot0 = &text_buffer;
                draw_text(f.slot0, f.x, f.y, 0);
            }
            else {
                f.y = f.y + 0x10;
                LoadStringA(app_instance, 0x220c, &text_buffer, 0xff);
                f.slot1 = &text_buffer;
                draw_text(f.slot1, f.x, f.y, 0);
            }
            if (DAT_006b7414 != 0) {
                trim_name(DAT_0069c920, f.trimmed);
                LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
                f.slot2 = &text_buffer;
                sprintf(f.text, f.slot2, prefixed_money_text(&DAT_00715f3c, DAT_006b7414), f.trimmed);
                f.y = f.y + 0x10;
                draw_text(f.text, f.x, f.y, 0);
                f.y = f.y + 0x10;
                f.y = f.y + 0x10;
                LoadStringA(app_instance, 0x1fec, &text_buffer, 0xff);
                f.slot3 = &text_buffer;
                draw_text(f.slot3, f.x, f.y, 0);
                if (f.amount != 0) {
                    LoadStringA(app_instance, 0x1fe0, &text_buffer, 0xff);
                    f.slot4 = &text_buffer;
                    sprintf(f.text, f.slot4, f.trimmed,
                        driver_name((&DAT_0069eee4)[(page_choice_3 + 4 + 0x40000000 - 0x40000000) * 0x34 + f.team * 0xe78]),
                        money_text(f.amount));
                    f.y = f.y + 0x10;
                    draw_text(f.text, f.x, f.y, 0);
                }
            }
        }
        else {
            f.driver = find_driver((int)player_team, page_choice_3) - 1;
            if (FUN_00429720(DAT_006b7424) == 0) {
                LoadStringA(app_instance, 0x3b8a, &text_buffer, 0xff);
                f.slot5 = &text_buffer;
                sprintf(f.text, f.slot5,
                    driver_name(page_choice_1),
                    &team_names +
                    (unsigned int)teams[(unsigned int)drivers[page_choice_1].team].name
                    * 0x14,
                    driver_name(page_choice_1));
                draw_text(f.text, f.x, f.y, 0);
                f.y = f.y + 0x10;
                return;
                goto join;
            }
            if ((FUN_004290b0(f.driver) == 0) || (f.driver < 0)) {
                LoadStringA(app_instance, 0x1fea, &text_buffer, 0xff);
                f.slot6 = &text_buffer;
                draw_text(f.slot6, f.x, f.y, 0);
            }
            else {
                LoadStringA(app_instance, 0x2782, &text_buffer, 0xff);
                f.slot7 = &text_buffer;
                sprintf(f.text, f.slot7,
                    driver_name(page_choice_1),
                    (unsigned int)drivers[f.driver].contract_races_left);
                draw_text(f.text, f.x, f.y, 0);
                f.y = f.y + 0x10;
            }
        join:
            f.y = f.y + 0x20;
            if (DAT_006b7414 != 0) {
                LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
                f.slot8 = &text_buffer;
                sprintf(f.text, f.slot8, prefixed_money_text(&DAT_00715f40, DAT_006b7414), DAT_0069c920);
                draw_text(f.text, f.x, f.y, 0);
                f.y = f.y + 0x20;
            }
            if (f.amount != 0) {
                LoadStringA(app_instance, 0x1fe0, &text_buffer, 0xff);
                f.slot9 = &text_buffer;
                sprintf(f.text, f.slot9, f.trimmed,
                    driver_name((&DAT_0069eee4)[(page_choice_3 + 4 + 0x40000000 - 0x40000000) * 0x34 + f.team * 0xe78]),
                    money_text(f.amount));
                f.y = f.y + 0x10;
                draw_text(f.text, f.x, f.y, 0);
            }
        }
    }
}
