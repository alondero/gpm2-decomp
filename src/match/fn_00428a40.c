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
extern int asking_price;
extern int offered_driver;
extern unsigned int replaced_driver;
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
int contract_length_is_allowed(int driver);
int driver_can_be_approached(int driver);
unsigned int next_contract_salary(unsigned int team, unsigned int role);
int driver_is_known(int driver);
int find_driver(unsigned int team, unsigned int seat);
char * trim_name(char *name, char *trimmed);
char *money_text(int amount);
char *prefixed_money_text(int prefix, int amount);
int sprintf();

void draw_signing_panel(void)
{
    char *this_slot9;
    char *slot8_3;
    char *slot7_3;
    char *slot6_3;
    char *slot5_3;
    char *slot4_3;
    char *slot3_3;
    char *slot2_3;
    char *slot1_3;
    char *slot0_3;
    int this_driver;
    char the_trimmed[80];
    unsigned int other_team;
    int amount_4;
    int i;
    int g;
    char this_text[300];
    unsigned int seat_index;

    i = 0x54;
    g = panel_x + 0x19;
    text_colour = 0xb;
    if (staff_kind == 8) {
        other_team = (unsigned int)drivers[replaced_driver].team;
        seat_index = (unsigned int)drivers[replaced_driver].seat;
        amount_4 = next_contract_salary(other_team, seat_index);
        if (page_subject == 0xe) {
            if (driver_is_known(page_choice_1) != 0) {
                i = i + 0x10;
                LoadStringA(app_instance, 0x3bb2, &text_buffer, 0xff);
                slot0_3 = &text_buffer;
                draw_text(slot0_3, g, i, 0);
            }
            else {
                i = i + 0x10;
                LoadStringA(app_instance, 0x220c, &text_buffer, 0xff);
                slot1_3 = &text_buffer;
                draw_text(slot1_3, g, i, 0);
            }
            if (asking_price != 0) {
                trim_name(DAT_0069c920, the_trimmed);
                LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
                slot2_3 = &text_buffer;
                sprintf(this_text, slot2_3, prefixed_money_text(&DAT_00715f3c, asking_price), the_trimmed);
                i = i + 0x10;
                draw_text(this_text, g, i, 0);
                i = i + 0x10;
                i = i + 0x10;
                LoadStringA(app_instance, 0x1fec, &text_buffer, 0xff);
                slot3_3 = &text_buffer;
                draw_text(slot3_3, g, i, 0);
                if (amount_4 != 0) {
                    LoadStringA(app_instance, 0x1fe0, &text_buffer, 0xff);
                    slot4_3 = &text_buffer;
                    sprintf(this_text, slot4_3, the_trimmed,
                        driver_name((&DAT_0069eee4)[(page_choice_3 + 4 + 0x40000000 - 0x40000000) * 0x34 + other_team * 0xe78]),
                        money_text(amount_4));
                    i = i + 0x10;
                    draw_text(this_text, g, i, 0);
                }
            }
        }
        else {
            this_driver = find_driver((int)player_team, page_choice_3) - 1;
            if (driver_can_be_approached(offered_driver) == 0) {
                LoadStringA(app_instance, 0x3b8a, &text_buffer, 0xff);
                slot5_3 = &text_buffer;
                sprintf(this_text, slot5_3,
                    driver_name(page_choice_1),
                    &team_names +
                    (unsigned int)teams[(unsigned int)drivers[page_choice_1].team].name
                    * 0x14,
                    driver_name(page_choice_1));
                draw_text(this_text, g, i, 0);
                i = i + 0x10;
                return;
                goto join;
            }
            if ((contract_length_is_allowed(this_driver) == 0) || (this_driver < 0)) {
                LoadStringA(app_instance, 0x1fea, &text_buffer, 0xff);
                slot6_3 = &text_buffer;
                draw_text(slot6_3, g, i, 0);
            }
            else {
                LoadStringA(app_instance, 0x2782, &text_buffer, 0xff);
                slot7_3 = &text_buffer;
                sprintf(this_text, slot7_3,
                    driver_name(page_choice_1),
                    (unsigned int)drivers[this_driver].contract_races_left);
                draw_text(this_text, g, i, 0);
                i = i + 0x10;
            }
        join:
            i = i + 0x20;
            if (asking_price != 0) {
                LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
                slot8_3 = &text_buffer;
                sprintf(this_text, slot8_3, prefixed_money_text(&DAT_00715f40, asking_price), DAT_0069c920);
                draw_text(this_text, g, i, 0);
                i = i + 0x20;
            }
            if (amount_4 != 0) {
                LoadStringA(app_instance, 0x1fe0, &text_buffer, 0xff);
                this_slot9 = &text_buffer;
                sprintf(this_text, this_slot9, the_trimmed,
                    driver_name((&DAT_0069eee4)[(page_choice_3 + 4 + 0x40000000 - 0x40000000) * 0x34 + other_team * 0xe78]),
                    money_text(amount_4));
                i = i + 0x10;
                draw_text(this_text, g, i, 0);
            }
        }
    }
}
