// MATCH: exact
// Oracle function at virtual address 0x004e3510.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strcpy
#include "engine.h"
#include "track.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char manufacturer_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_0071aab4;
extern unsigned char DAT_0071aab8;
extern unsigned char DAT_0071aabc;
extern unsigned char DAT_0071aac0;
extern unsigned char DAT_0071aac4;
extern unsigned char DAT_0071aac8;
extern unsigned char DAT_0071aacc;
extern unsigned char *country_names;
extern unsigned char *manager_names;
extern char s__s___s_0071aaac[];
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
unsigned char * next_contract(int team, int role);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int icon_bar_action(void);
char * trim_name(char *name, char *trimmed);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();
int strcat();
int strcpy();

void draw_personnel_summary_page(void)
{
    char *slot18_2;
    char *this_slot19;
    char *slot17_2;
    char *slot16_2;
    char *slot15_2;
    char *slot14_2;
    char *slot13_2;
    char *slot12_2;
    char *slot11_2;
    char *slot10_2;
    char *slot9_2;
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    char *slot20_2;
    int local_2;
    unsigned int local_1;
    int this_loopj;
    int switchi_2;
    int the_ypos;
    unsigned char *the_contract;
    int engine_seasons_8;
    char trimmed_3[92];
    char trimmed_2[92];

    switchi_2 = 0;
    draw_page_background(0x39);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b3b, &title_buffer, 0xff);
    slot20_2 = &title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_text_pair(slot0_2, slot20_2, 0x2d, 0x38);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22c3, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    draw_text(slot1_2, 0xa7, 0x79, 0);
    LoadStringA(app_instance, 0x22c4, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_text(slot2_2, 0x14e, 0x79, 0);
    LoadStringA(app_instance, 0x22c5, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_text(slot3_2, 0x7e, 0xf8, 0);
    LoadStringA(app_instance, 0x22c6, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_text(slot4_2, 0x13e, 0xf8, 0);
    LoadStringA(app_instance, 0x22c7, &text_buffer, 0xff);
    slot5_2 = &text_buffer;
    draw_text(slot5_2, 0x129, 0x177, 0);
    LoadStringA(app_instance, 100, &text_buffer, 0xff);
    slot6_2 = &text_buffer;
    draw_text(slot6_2, 0x32, 0x5a, 0);
    LoadStringA(app_instance, 0x65, &text_buffer, 0xff);
    slot7_2 = &text_buffer;
    draw_text(slot7_2, 0x121, 0x5a, 0);
    the_ypos = 0x78;
    for (this_loopj = 0; this_loopj < 5; this_loopj = this_loopj + 1) {
        the_ypos = the_ypos + 0x14;
        LoadStringA(app_instance, this_loopj + 0x66, &text_buffer, 0xff);
        this_slot8 = &text_buffer;
        draw_text(this_slot8, 0x31, the_ypos, 0);
    }
    the_ypos = 0xf8;
    for (this_loopj = 0; this_loopj < 3; this_loopj = this_loopj + 1) {
        the_ypos = the_ypos + 0x14;
        LoadStringA(app_instance, this_loopj + 0x6b, &text_buffer, 0xff);
        slot9_2 = &text_buffer;
        draw_text(slot9_2, 0x31, the_ypos, 0);
    }
    the_ypos = 0x146;
    for (this_loopj = 0; this_loopj < 3; this_loopj = this_loopj + 1) {
        the_ypos = the_ypos + 0x14;
        LoadStringA(app_instance, this_loopj + 0x6e, &text_buffer, 0xff);
        slot10_2 = &text_buffer;
        draw_text(slot10_2, 0x31, the_ypos, 0);
    }
    LoadStringA(app_instance, 0x71, &text_buffer, 0xff);
    slot11_2 = &text_buffer;
    draw_text(slot11_2, 0x129, 0x158, 0);
    text_colour = 0xdc;
    for (switchi_2 = 0; switchi_2 < 0xf; switchi_2 = switchi_2 + 1) {
        engine_seasons_8 = -1;
        local_1 = -1;
        trimmed_2[0] = 0;
        switch(switchi_2) {
        case 0:
            strcpy(trimmed_3, (&manager_names)[teams[page_choice_1].manager]
                );
            draw_text(trimmed_3, 0x9e, 0x5a, 0);
            break;
        case 1:
            sprintf(trimmed_3, s__s___s_0071aaac,
                tracks[(unsigned int)teams[page_choice_1].home_circuit].name,
                (&country_names)
                [tracks[(unsigned int)teams[page_choice_1].home_circuit].country]
                );
            draw_text(trimmed_3, 0x169, 0x5a, 0);
            break;
        case 2:
            local_2 = find_designer(page_choice_1);
            strcpy(trimmed_3, &designer_names + (char)designers[local_2].id * 0x14);
            if (0 < designers[local_2].contract_left) {
                local_2 = (unsigned int)teams[page_choice_1].contracts[0].person;
                if (local_2 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    slot12_2 = &text_buffer;
                    strcpy(trimmed_2, slot12_2);
                }
                else if (local_2 == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x3c6);
                }
                else {
                    strcpy(trimmed_2, &designer_names + (char)designers[local_2].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0x8e, 0);
            draw_text(trimmed_2, 0x14d, 0x8e, 0);
            break;
        case 3:
            local_2 = find_engineer(page_choice_1);
            strcpy(trimmed_3, &engineer_names + (char)engineers[local_2].id * 0x14);
            if (0 < engineers[local_2].contract_left) {
                local_2 = (unsigned int)teams[page_choice_1].contracts[1].person;
                if (local_2 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    slot13_2 = &text_buffer;
                    strcpy(trimmed_2, slot13_2);
                }
                else if (local_2 == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x3fa);
                }
                else {
                    strcpy(trimmed_2, &engineer_names + (char)engineers[local_2].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0xa2, 0);
            draw_text(trimmed_2, 0x14d, 0xa2, 0);
            break;
        case 4:
            local_2 = find_mechanic(page_choice_1);
            strcpy(trimmed_3, &mechanic_names + (char)designers[local_2].id * 0x14);
            if (0 < mechanics[local_2].contract_left) {
                local_2 = (unsigned int)teams[page_choice_1].contracts[2].person;
                if (local_2 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    slot14_2 = &text_buffer;
                    strcpy(trimmed_2, slot14_2);
                }
                else if (local_2 == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x42e);
                }
                else {
                    strcpy(trimmed_2, &mechanic_names + (char)mechanics[local_2].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0xb6, 0);
            draw_text(trimmed_2, 0x14d, 0xb6, 0);
            break;
        case 5:
            local_2 = find_commercial_manager(page_choice_1);
            strcpy(trimmed_3, &commercial_manager_names + (char)designers[local_2].id * 0x14);
            if (0 < commercial_managers[local_2].contract_left) {
                local_2 = (unsigned int)teams[page_choice_1].contracts[3].person;
                if (local_2 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    slot15_2 = &text_buffer;
                    strcpy(trimmed_2, slot15_2);
                }
                else if (local_2 == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x462);
                }
                else {
                    strcpy(trimmed_2, &commercial_manager_names + (char)commercial_managers[local_2].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0xca, 0);
            draw_text(trimmed_2, 0x14d, 0xca, 0);
            break;
        case 6:
            trim_name(&manufacturer_names +
                engines[(unsigned int)teams[page_choice_1].engine].manufacturer *
                0x14, trimmed_3);
            strcat(trimmed_3, &DAT_0071aab4);
            strcat(trimmed_3, (&country_names)
                [engines[(unsigned int)teams[page_choice_1].engine].country]);
            engine_seasons_8 = teams[page_choice_1].engine_seasons;
            if (teams[page_choice_1].engine_races_left != 16) {
                trim_name(&manufacturer_names + (unsigned int)teams[page_choice_1].engine_races_left * 0x14,
                    trimmed_2);
                strcat(trimmed_2, &DAT_0071aab8);
                strcat(trimmed_2, (&country_names)
                    [engines[(unsigned int)teams[page_choice_1].engine_races_left].country]);
            }
            else if (0 <= engine_seasons_8) {
                LoadStringA(app_instance, 0x106a, &text_buffer, 0xff);
                slot16_2 = &text_buffer;
                sprintf(trimmed_2, slot16_2, (unsigned int)engine_seasons_8);
            }
            draw_text(trimmed_3, 0xa5, 0xde, 0);
            draw_text(trimmed_2, 0x14d, 0xde, 0);
            break;
        case 7:
        case 8:
        case 9:
            local_2 = find_driver(page_choice_1, switchi_2 - 7) - 1;
            if (local_2 < 0) break;
            LoadStringA(app_instance, 0x22c8, &text_buffer, 0xff);
            slot17_2 = &text_buffer;
            sprintf(trimmed_3, slot17_2, driver_name(local_2),
                (unsigned int)drivers[local_2].contract_races_left);
            draw_text(trimmed_3, 0x7c, (switchi_2 - 7) * 0x14 + 0x10c, 0);
            the_contract = (unsigned char *)next_contract(page_choice_1, switchi_2 - 7);
            if (the_contract[0x30] != 0) {
                local_2 = (unsigned int)*the_contract;
                if (local_2 < 0x4e) {
                    LoadStringA(app_instance, 0x22c8, &text_buffer, 0xff);
                    this_slot19 = &text_buffer;
                    sprintf(trimmed_3, this_slot19, driver_name(local_2), (unsigned int)the_contract[6]);
                    draw_text(trimmed_3, 0x143, (switchi_2 - 7) * 0x14 + 0x10c, 0);
                }
            }
            else {
                LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                slot18_2 = &text_buffer;
                draw_text(slot18_2, 0x143, (switchi_2 - 7) * 0x14 + 0x10c, 0);
            }
            break;
        case 10:
            sprintf(trimmed_3, &DAT_0071aabc, (unsigned int)teams[page_choice_1].season_wins);
            draw_text(trimmed_3, 0xd4, 0x158, 0);
            break;
        case 0xb:
            sprintf(trimmed_3, &DAT_0071aac0, (unsigned int)teams[page_choice_1].season_seconds);
            draw_text(trimmed_3, 0xd4, 0x16c, 0);
            break;
        case 0xc:
            sprintf(trimmed_3, &DAT_0071aac4, (unsigned int)teams[page_choice_1].season_thirds);
            draw_text(trimmed_3, 0xd4, 0x180, 0);
            break;
        case 0xd:
            sprintf(trimmed_3, &DAT_0071aac8, (unsigned int)teams[page_choice_1].points);
            draw_text(trimmed_3, 0x1cc, 0x158, 0);
            break;
        case 0xe:
            sprintf(trimmed_3, &DAT_0071aacc, teams[page_choice_1].position + 1);
            draw_text(trimmed_3, 0x1cc, 0x178, 0);
            break;
        default:
            icon_bar_action();
            break;
        }
    }
    draw_picture(teams[page_choice_1].livery, 0x192, 0x30, 0x80, 0x1e, graphics_buffer);
}
