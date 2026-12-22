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
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned int DAT_0069c994;
extern unsigned char mechanic_names;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_0069defe;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006b6604;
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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
unsigned char * FUN_0042aef0(int param_1, int param_2);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_00450ad0(void);
char * trim_name(char *param_1, char *param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcat();
int strcpy();

void FUN_004e3510(void)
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
        unsigned char *pbVar5;
        int bVar1;
        char local_bc[92];
        char local_60[92];
    } f;

    f.switchi = 0;
    FUN_0040bd30(0x39);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b3b, &title_buffer, 0xff);
    f.slot20 = &title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    FUN_004e4810(f.slot0, f.slot20, 0x2d, 0x38);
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
        f.bVar1 = -1;
        f.uVar4 = -1;
        f.local_60[0] = 0;
        switch(f.switchi) {
        case 0:
            strcpy(f.local_bc, (&manager_names)[teams[DAT_0069c994].manager]
                );
            draw_text(f.local_bc, 0x9e, 0x5a, 0);
            break;
        case 1:
            sprintf(f.local_bc, s__s___s_0071aaac,
                &DAT_006b65f0 + (unsigned int)teams[DAT_0069c994].home_circuit * 0x94,
                (&country_names)
                [*(short *)(&DAT_006b6604 + (unsigned int)teams[DAT_0069c994].home_circuit * 0x94)]
                );
            draw_text(f.local_bc, 0x169, 0x5a, 0);
            break;
        case 2:
            f.iVar3 = FUN_00441650(DAT_0069c994);
            strcpy(f.local_bc, &designer_names + (char)designers[f.iVar3].id * 0x14);
            if (0 < designers[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[DAT_0069c994].contracts[0].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot12 = &text_buffer;
                    strcpy(f.local_60, f.slot12);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.local_60, (char *)&teams[DAT_0069c994] + 0x3c6);
                }
                else {
                    strcpy(f.local_60, &designer_names + (char)designers[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.local_60, f.local_bc);
            }
            draw_text(f.local_bc, 0xa5, 0x8e, 0);
            draw_text(f.local_60, 0x14d, 0x8e, 0);
            break;
        case 3:
            f.iVar3 = FUN_004416b0(DAT_0069c994);
            strcpy(f.local_bc, &engineer_names + (char)engineers[f.iVar3].id * 0x14);
            if (0 < engineers[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[DAT_0069c994].contracts[1].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot13 = &text_buffer;
                    strcpy(f.local_60, f.slot13);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.local_60, (char *)&teams[DAT_0069c994] + 0x3fa);
                }
                else {
                    strcpy(f.local_60, &engineer_names + (char)engineers[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.local_60, f.local_bc);
            }
            draw_text(f.local_bc, 0xa5, 0xa2, 0);
            draw_text(f.local_60, 0x14d, 0xa2, 0);
            break;
        case 4:
            f.iVar3 = FUN_00441710(DAT_0069c994);
            strcpy(f.local_bc, &mechanic_names + (char)designers[f.iVar3].id * 0x14);
            if (0 < mechanics[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[DAT_0069c994].contracts[2].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot14 = &text_buffer;
                    strcpy(f.local_60, f.slot14);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.local_60, (char *)&teams[DAT_0069c994] + 0x42e);
                }
                else {
                    strcpy(f.local_60, &mechanic_names + (char)mechanics[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.local_60, f.local_bc);
            }
            draw_text(f.local_bc, 0xa5, 0xb6, 0);
            draw_text(f.local_60, 0x14d, 0xb6, 0);
            break;
        case 5:
            f.iVar3 = FUN_00441770(DAT_0069c994);
            strcpy(f.local_bc, &commercial_manager_names + (char)designers[f.iVar3].id * 0x14);
            if (0 < commercial_managers[f.iVar3].contract_left) {
                f.iVar3 = (unsigned int)teams[DAT_0069c994].contracts[3].person;
                if (f.iVar3 == 0x21) {
                    LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                    f.slot15 = &text_buffer;
                    strcpy(f.local_60, f.slot15);
                }
                else if (f.iVar3 == 0x20) {
                    strcpy(f.local_60, (char *)&teams[DAT_0069c994] + 0x462);
                }
                else {
                    strcpy(f.local_60, &commercial_manager_names + (char)commercial_managers[f.iVar3].id * 0x14);
                }
            }
            else {
                strcpy(f.local_60, f.local_bc);
            }
            draw_text(f.local_bc, 0xa5, 0xca, 0);
            draw_text(f.local_60, 0x14d, 0xca, 0);
            break;
        case 6:
            trim_name(&DAT_006b60d0 +
                (char)(&DAT_0069defd)[(unsigned int)teams[DAT_0069c994].engine * 0x20] *
                0x14, f.local_bc);
            strcat(f.local_bc, &DAT_0071aab4);
            strcat(f.local_bc, (&country_names)
                [*(short *)(&DAT_0069defe +
                (unsigned int)teams[DAT_0069c994].engine * 0x20)]);
            f.bVar1 = teams[DAT_0069c994].field_007;
            if (teams[DAT_0069c994].engine_races_left != 16) {
                trim_name(&DAT_006b60d0 + (unsigned int)teams[DAT_0069c994].engine_races_left * 0x14,
                    f.local_60);
                strcat(f.local_60, &DAT_0071aab8);
                strcat(f.local_60, (&country_names)
                    [*(short *)(&DAT_0069defe +
                    (unsigned int)teams[DAT_0069c994].engine_races_left * 0x20)]);
            }
            else if (0 <= f.bVar1) {
                LoadStringA(app_instance, 0x106a, &text_buffer, 0xff);
                f.slot16 = &text_buffer;
                sprintf(f.local_60, f.slot16, (unsigned int)f.bVar1);
            }
            draw_text(f.local_bc, 0xa5, 0xde, 0);
            draw_text(f.local_60, 0x14d, 0xde, 0);
            break;
        case 7:
        case 8:
        case 9:
            f.iVar3 = find_driver(DAT_0069c994, f.switchi - 7) - 1;
            if (f.iVar3 < 0) break;
            LoadStringA(app_instance, 0x22c8, &text_buffer, 0xff);
            f.slot17 = &text_buffer;
            sprintf(f.local_bc, f.slot17, driver_name(f.iVar3),
                (unsigned int)drivers[f.iVar3].contract_races_left);
            draw_text(f.local_bc, 0x7c, (f.switchi - 7) * 0x14 + 0x10c, 0);
            f.pbVar5 = (unsigned char *)FUN_0042aef0(DAT_0069c994, f.switchi - 7);
            if (f.pbVar5[0x30] != 0) {
                f.iVar3 = (unsigned int)*f.pbVar5;
                if (f.iVar3 < 0x4e) {
                    LoadStringA(app_instance, 0x22c8, &text_buffer, 0xff);
                    f.slot19 = &text_buffer;
                    sprintf(f.local_bc, f.slot19, driver_name(f.iVar3), (unsigned int)f.pbVar5[6]);
                    draw_text(f.local_bc, 0x143, (f.switchi - 7) * 0x14 + 0x10c, 0);
                }
            }
            else {
                LoadStringA(app_instance, 0x21ff, &text_buffer, 0xff);
                f.slot18 = &text_buffer;
                draw_text(f.slot18, 0x143, (f.switchi - 7) * 0x14 + 0x10c, 0);
            }
            break;
        case 10:
            sprintf(f.local_bc, &DAT_0071aabc, (unsigned int)teams[DAT_0069c994].season_wins);
            draw_text(f.local_bc, 0xd4, 0x158, 0);
            break;
        case 0xb:
            sprintf(f.local_bc, &DAT_0071aac0, (unsigned int)teams[DAT_0069c994].season_seconds);
            draw_text(f.local_bc, 0xd4, 0x16c, 0);
            break;
        case 0xc:
            sprintf(f.local_bc, &DAT_0071aac4, (unsigned int)teams[DAT_0069c994].season_thirds);
            draw_text(f.local_bc, 0xd4, 0x180, 0);
            break;
        case 0xd:
            sprintf(f.local_bc, &DAT_0071aac8, (unsigned int)teams[DAT_0069c994].points);
            draw_text(f.local_bc, 0x1cc, 0x158, 0);
            break;
        case 0xe:
            sprintf(f.local_bc, &DAT_0071aacc, teams[DAT_0069c994].position + 1);
            draw_text(f.local_bc, 0x1cc, 0x178, 0);
            break;
        default:
            FUN_00450ad0();
            break;
        }
    }
    draw_picture(teams[DAT_0069c994].livery, 0x192, 0x30, 0x80, 0x1e, graphics_buffer);
}
