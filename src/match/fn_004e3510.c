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
    struct frame {
        char *slot18;
        char *slot19;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
        char *slot12;
        char *slot11;
        char *slot10;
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
        char *slot20;
        int iVar3;
        unsigned int uVar4;
        int loopj;
        int switchi;
        int ypos;
        unsigned char *contract;
        int engine_seasons;
        char trimmed[92];
        char trimmed_2[92];
    } f;

    f.switchi = 0;
    draw_page_background(0x39);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b3b, &title_buffer, 0xff);
    f.slot20 = &title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    draw_text_pair(f.slot0, f.slot20, 0x2d, 0x38);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22c3, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_text(f.slot1, 0xa7, 0x79, 0);
    LoadStringA(app_instance, 0x22c4, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_text(f.slot2, 0x14e, 0x79, 0);
    LoadStringA(app_instance, 0x22c5, &text_buffer, 0xff);
    f.slot3 = &text_buffer;
    draw_text(f.slot3, 0x7e, 0xf8, 0);
    LoadStringA(app_instance, 0x22c6, &text_buffer, 0xff);
    f.slot4 = &text_buffer;
    draw_text(f.slot4, 0x13e, 0xf8, 0);
    LoadStringA(app_instance, 0x22c7, &text_buffer, 0xff);
    f.slot5 = &text_buffer;
    draw_text(f.slot5, 0x129, 0x177, 0);
    LoadStringA(app_instance, 100, &text_buffer, 0xff);
    f.slot6 = &text_buffer;
    draw_text(f.slot6, 0x32, 0x5a, 0);
    LoadStringA(app_instance, 0x65, &text_buffer, 0xff);
    f.slot7 = &text_buffer;
    draw_text(f.slot7, 0x121, 0x5a, 0);
    f.ypos = 0x78;
    for (f.loopj = 0; f.loopj < 5; f.loopj = f.loopj + 1) {
        f.ypos = f.ypos + 0x14;
        LoadStringA(app_instance, f.loopj + 0x66, &text_buffer, 0xff);
        f.slot8 = &text_buffer;
        draw_text(f.slot8, 0x31, f.ypos, 0);
    }
    f.ypos = 0xf8;
    for (f.loopj = 0; f.loopj < 3; f.loopj = f.loopj + 1) {
        f.ypos = f.ypos + 0x14;
        LoadStringA(app_instance, f.loopj + 0x6b, &text_buffer, 0xff);
        f.slot9 = &text_buffer;
        draw_text(f.slot9, 0x31, f.ypos, 0);
    }
    f.ypos = 0x146;
    for (f.loopj = 0; f.loopj < 3; f.loopj = f.loopj + 1) {
        f.ypos = f.ypos + 0x14;
        LoadStringA(app_instance, f.loopj + 0x6e, &text_buffer, 0xff);
        f.slot10 = &text_buffer;
        draw_text(f.slot10, 0x31, f.ypos, 0);
    }
    LoadStringA(app_instance, 0x71, &text_buffer, 0xff);
    f.slot11 = &text_buffer;
    draw_text(f.slot11, 0x129, 0x158, 0);
    text_colour = 0xdc;
    for (f.switchi = 0; f.switchi < 0xf; f.switchi = f.switchi + 1) {
        f.engine_seasons = -1;
        f.uVar4 = -1;
        f.trimmed_2[0] = 0;
        switch(f.switchi) {
        case 0:
            strcpy(f.trimmed, (&manager_names)[teams[page_choice_1].manager]
                );
            draw_text(f.trimmed, 0x9e, 0x5a, 0);
            break;
        case 1:
            sprintf(f.trimmed, s__s___s_0071aaac,
                tracks[(unsigned int)teams[page_choice_1].home_circuit].name,
                (&country_names)
                [tracks[(unsigned int)teams[page_choice_1].home_circuit].country]
                );
            draw_text(f.trimmed, 0x169, 0x5a, 0);
            break;
        case 2:
            f.iVar3 = find_designer(page_choice_1);
            strcpy(f.trimmed, &designer_names + (char)designers[f.iVar3].id * 0x14);
            if (0 < designers[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[page_choice_1].contracts[0].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot12 = &text_buffer;
                    strcpy(f.trimmed_2, f.slot12);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.trimmed_2, (char *)&teams[page_choice_1] + 0x3c6);
                }
                else {
                    strcpy(f.trimmed_2, &designer_names + (char)designers[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.trimmed_2, f.trimmed);
            }
            draw_text(f.trimmed, 0xa5, 0x8e, 0);
            draw_text(f.trimmed_2, 0x14d, 0x8e, 0);
            break;
        case 3:
            f.iVar3 = find_engineer(page_choice_1);
            strcpy(f.trimmed, &engineer_names + (char)engineers[f.iVar3].id * 0x14);
            if (0 < engineers[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[page_choice_1].contracts[1].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot13 = &text_buffer;
                    strcpy(f.trimmed_2, f.slot13);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.trimmed_2, (char *)&teams[page_choice_1] + 0x3fa);
                }
                else {
                    strcpy(f.trimmed_2, &engineer_names + (char)engineers[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.trimmed_2, f.trimmed);
            }
            draw_text(f.trimmed, 0xa5, 0xa2, 0);
            draw_text(f.trimmed_2, 0x14d, 0xa2, 0);
            break;
        case 4:
            f.iVar3 = find_mechanic(page_choice_1);
            strcpy(f.trimmed, &mechanic_names + (char)designers[f.iVar3].id * 0x14);
            if (0 < mechanics[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[page_choice_1].contracts[2].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot14 = &text_buffer;
                    strcpy(f.trimmed_2, f.slot14);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.trimmed_2, (char *)&teams[page_choice_1] + 0x42e);
                }
                else {
                    strcpy(f.trimmed_2, &mechanic_names + (char)mechanics[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.trimmed_2, f.trimmed);
            }
            draw_text(f.trimmed, 0xa5, 0xb6, 0);
            draw_text(f.trimmed_2, 0x14d, 0xb6, 0);
            break;
        case 5:
            f.iVar3 = find_commercial_manager(page_choice_1);
            strcpy(f.trimmed, &commercial_manager_names + (char)designers[f.iVar3].id * 0x14);
            if (0 < commercial_managers[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[page_choice_1].contracts[3].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot15 = &text_buffer;
                    strcpy(f.trimmed_2, f.slot15);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.trimmed_2, (char *)&teams[page_choice_1] + 0x462);
                }
                else {
                    strcpy(f.trimmed_2, &commercial_manager_names + (char)commercial_managers[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.trimmed_2, f.trimmed);
            }
            draw_text(f.trimmed, 0xa5, 0xca, 0);
            draw_text(f.trimmed_2, 0x14d, 0xca, 0);
            break;
        case 6:
            trim_name(&manufacturer_names +
                engines[(unsigned int)teams[page_choice_1].engine].manufacturer *
                0x14, f.trimmed);
            strcat(f.trimmed, &DAT_0071aab4);
            strcat(f.trimmed, (&country_names)
                [engines[(unsigned int)teams[page_choice_1].engine].country]);
            f.engine_seasons = teams[page_choice_1].engine_seasons;
            if (teams[page_choice_1].engine_races_left != 16) {
                trim_name(&manufacturer_names + (unsigned int)teams[page_choice_1].engine_races_left * 0x14,
                    f.trimmed_2);
                strcat(f.trimmed_2, &DAT_0071aab8);
                strcat(f.trimmed_2, (&country_names)
                    [engines[(unsigned int)teams[page_choice_1].engine_races_left].country]);
            }
            else if (0 <= f.engine_seasons) {
                LoadStringA(app_instance, 0x106a, &text_buffer, 0xff);
                f.slot16 = &text_buffer;
                sprintf(f.trimmed_2, f.slot16, (unsigned int)f.engine_seasons);
            }
            draw_text(f.trimmed, 0xa5, 0xde, 0);
            draw_text(f.trimmed_2, 0x14d, 0xde, 0);
            break;
        case 7:
        case 8:
        case 9:
            f.iVar3 = find_driver(page_choice_1, f.switchi - 7) - 1;
            if (f.iVar3 < 0) break;
            LoadStringA(app_instance, 0x22c8, &text_buffer, 0xff);
            f.slot17 = &text_buffer;
            sprintf(f.trimmed, f.slot17, driver_name(f.iVar3),
                (unsigned int)drivers[f.iVar3].contract_races_left);
            draw_text(f.trimmed, 0x7c, (f.switchi - 7) * 0x14 + 0x10c, 0);
            f.contract = (unsigned char *)next_contract(page_choice_1, f.switchi - 7);
            if (f.contract[0x30] != 0) {
                f.iVar3 = (unsigned int)*f.contract;
                if (f.iVar3 < 0x4e) {
                    LoadStringA(app_instance, 0x22c8, &text_buffer, 0xff);
                    f.slot19 = &text_buffer;
                    sprintf(f.trimmed, f.slot19, driver_name(f.iVar3), (unsigned int)f.contract[6]);
                    draw_text(f.trimmed, 0x143, (f.switchi - 7) * 0x14 + 0x10c, 0);
                }
            }
            else {
                LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                f.slot18 = &text_buffer;
                draw_text(f.slot18, 0x143, (f.switchi - 7) * 0x14 + 0x10c, 0);
            }
            break;
        case 10:
            sprintf(f.trimmed, &DAT_0071aabc, (unsigned int)teams[page_choice_1].season_wins);
            draw_text(f.trimmed, 0xd4, 0x158, 0);
            break;
        case 0xb:
            sprintf(f.trimmed, &DAT_0071aac0, (unsigned int)teams[page_choice_1].season_seconds);
            draw_text(f.trimmed, 0xd4, 0x16c, 0);
            break;
        case 0xc:
            sprintf(f.trimmed, &DAT_0071aac4, (unsigned int)teams[page_choice_1].season_thirds);
            draw_text(f.trimmed, 0xd4, 0x180, 0);
            break;
        case 0xd:
            sprintf(f.trimmed, &DAT_0071aac8, (unsigned int)teams[page_choice_1].points);
            draw_text(f.trimmed, 0x1cc, 0x158, 0);
            break;
        case 0xe:
            sprintf(f.trimmed, &DAT_0071aacc, teams[page_choice_1].position + 1);
            draw_text(f.trimmed, 0x1cc, 0x178, 0);
            break;
        default:
            icon_bar_action();
            break;
        }
    }
    draw_picture(teams[page_choice_1].livery, 0x192, 0x30, 0x80, 0x1e, graphics_buffer);
}
