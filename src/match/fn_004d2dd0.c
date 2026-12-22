// MATCH: exact
// Oracle function at virtual address 0x004d2dd0.

#include "team.h"

extern int DAT_0069c998;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char driver_names;
extern char commercial_manager_names;
extern short player_team;
extern char text_colour;
extern char DAT_0071a004;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern unsigned char *manager_names;
extern unsigned char *PTR_s_Side_Pods_0071d35c;
extern char s_1__DRIVER_AIDS_0071a070[];
extern char s_2__INTERNAL_PARTS_0071a080[];
extern char s_3__EXTERNAL_PARTS_0071a094[];
extern char s_4__EXIT_0071a0a8[];
extern char s_Animate_0071a284[];
extern char s_Ballast_0071a110[];
extern char s_ENTER_PASSWORD_0071a014[];
extern char s_Filename_0071a258[];
extern char s_Frames_0071a274[];
extern char s_Height_0071a26c[];
extern char s_Import_0071a27c[];
extern char s_MANAGER_0071a00c[];
extern char s_Next____0071a234[];
extern char s_OPTION_13___CAR_EXTERNALS_0071a12c[];
extern char s_OPTION_13___CAR_INTERNALS_0071a0f4[];
extern char s_OPTION_13___COMMERCIAL_0071a1a4[];
extern char s_OPTION_13___DESIGNERS_0071a174[];
extern char s_OPTION_13___DRIVERS__page_1__0071a1d4[];
extern char s_OPTION_13___DRIVERS__page_2__0071a1f4[];
extern char s_OPTION_13___DRIVERS__page_3__0071a214[];
extern char s_OPTION_13___DRIVER_AIDS_0071a0c8[];
extern char s_OPTION_13___ENGINEERS_0071a18c[];
extern char s_OPTION_13___MAIN_MENU_0071a058[];
extern char s_OPTION_13___MECHANIC_0071a1bc[];
extern char s_OPTION_13___RAW_EDY_IMPORT_0071a23c[];
extern char s_OPTION_13___SYSTEM_SECURITY_00719fe8[];
extern char s_OPTION_13___TEAM_DATA_0071a15c[];
extern char s_Please_enter_your_password__0071a03c[];
extern char s_Please_select_1_to_4_0071a0b0[];
extern char s_Return_to_main_menu_0071a0e0[];
extern char s_Return_to_main_menu_0071a118[];
extern char s_Return_to_main_menu_0071a148[];
extern char s_Width_0071a264[];
extern char s_str_0071a024[];
extern char s_str_0071a02c[];
extern char s_str_0071a034[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004d38a0(int param_1, int param_2);

void FUN_004d2dd0(unsigned int param_1)
{
    int local_8;

    local_8 = 0;
    text_colour = 0xb;
    switch(param_1) {
    case 0:
        draw_text(s_OPTION_13___SYSTEM_SECURITY_00719fe8, 0xfa, 0x23, 0);
        draw_text(&DAT_0071a004, 0x96, 0x50, 0);
        draw_text(s_MANAGER_0071a00c, 0x96, 0x6e, 0);
        draw_text(s_ENTER_PASSWORD_0071a014, 0x96, 0x8c, 0);
        draw_text(s_str_0071a024, 0x122, 0x50, 0);
        draw_text(s_str_0071a02c, 0x122, 0x6e, 0);
        draw_text(s_str_0071a034, 0x122, 0x8c, 0);
        draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x15e, 0x50
            , 0);
        draw_text((&manager_names)[teams[player_team].manager],
            0x15e, 0x6e, 0);
        draw_text(s_Please_enter_your_password__0071a03c, 0x96, 0xd7, 0);
        break;
    case 1:
        draw_text(s_OPTION_13___MAIN_MENU_0071a058, 0xfa, 0x23, 0);
        draw_text(s_1__DRIVER_AIDS_0071a070, 200, 0x50, 0);
        draw_text(s_2__INTERNAL_PARTS_0071a080, 200, 100, 0);
        draw_text(s_3__EXTERNAL_PARTS_0071a094, 200, 0x78, 0);
        draw_text(s_4__EXIT_0071a0a8, 200, 0x8c, 0);
        draw_text(s_Please_select_1_to_4_0071a0b0, 0x1b8, 300, 0);
        break;
    case 2:
        draw_text(s_OPTION_13___DRIVER_AIDS_0071a0c8, 0xfa, 0x23, 0);
        for (; local_8 < 9; local_8 = local_8 + 1) {
            draw_number(local_8 + 1, 200, local_8 * 0x14 + 0x50, 0);
            draw_text((&PTR_s_Active_Suspension_0071e6f8)[local_8], 0xdc, local_8 * 0x14 + 0x50, 0);
            FUN_004d38a0(local_8, 0);
        }
        draw_text(s_Return_to_main_menu_0071a0e0, 0x1b8, 300, 0);
        break;
    case 3:
        draw_text(s_OPTION_13___CAR_INTERNALS_0071a0f4, 0xfa, 0x23, 0);
        for (; local_8 < 0xb; local_8 = local_8 + 1) {
            draw_number(local_8 + 1, 200, local_8 * 0x14 + 0x50, 0);
            if (local_8 == 10) {
                draw_text(s_Ballast_0071a110, 0xdc, local_8 * 0x14 + 0x50, 0);
            }
            else {
                draw_text((&PTR_s_Electrical_System_0071d330)[local_8], 0xdc, local_8 * 0x14 + 0x50, 0);
            }
            FUN_004d38a0(local_8, 0);
        }
        draw_text(s_Return_to_main_menu_0071a118, 0x1b8, 300, 0);
        break;
    case 4:
        draw_text(s_OPTION_13___CAR_EXTERNALS_0071a12c, 0xfa, 0x23, 0);
        for (; local_8 < 6; local_8 = local_8 + 1) {
            draw_number(local_8 + 1, 200, local_8 * 0x14 + 0x50, 0);
            draw_text((&PTR_s_Side_Pods_0071d35c)[local_8], 0xdc, local_8 * 0x14 + 0x50, 0);
            FUN_004d38a0(local_8, 0);
        }
        draw_text(s_Return_to_main_menu_0071a148, 0x1b8, 300, 0);
        break;
    case 10:
        switch(DAT_0069c998) {
        case 0:
            draw_text(s_OPTION_13___TEAM_DATA_0071a15c, 0xfa, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&team_names + (unsigned int)teams[local_8].name * 0x14, 100,
                    local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 1:
            draw_text(s_OPTION_13___DESIGNERS_0071a174, 0xfa, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&designer_names + local_8 * 0x14, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 2:
            draw_text(s_OPTION_13___ENGINEERS_0071a18c, 0xfa, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&engineer_names + local_8 * 0x14, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 3:
            draw_text(s_OPTION_13___COMMERCIAL_0071a1a4, 0xfa, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&commercial_manager_names + local_8 * 0x14, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 4:
            draw_text(s_OPTION_13___MECHANIC_0071a1bc, 0xfa, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&mechanic_names + local_8 * 0x14, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 5:
            draw_text(s_OPTION_13___DRIVERS__page_1__0071a1d4, 0xe6, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&driver_names + local_8 * 0x15, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 6:
            draw_text(s_OPTION_13___DRIVERS__page_2__0071a1f4, 0xe6, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&driver_names + (local_8 + 0x10) * 0x15, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        case 7:
            draw_text(s_OPTION_13___DRIVERS__page_3__0071a214, 0xe6, 0x23, 0);
            for (; local_8 < 0x10; local_8 = local_8 + 1) {
                draw_text(&driver_names + (local_8 + 0x20) * 0x15, 100, local_8 * 0xf + 0x3c, 0);
            }
            break;
        }
        draw_text(s_Next____0071a234, 100, local_8 * 0xf + 0x3c, 0);
        FUN_00427b70(0x140, 0x37, 0x104, 0x104, 10);
        break;
    case 0xb:
        draw_text(s_OPTION_13___RAW_EDY_IMPORT_0071a23c, 0xfa, 0x23, 0);
        FUN_00427b70(0xe6, 0x3c, 0x168, 0xfa, 0xe);
        draw_text(s_Filename_0071a258, 0x32, 0x8c, 0);
        draw_text(s_Width_0071a264, 0x32, 0xaa, 0);
        draw_text(s_Height_0071a26c, 0x32, 200, 0);
        draw_text(s_Frames_0071a274, 0x32, 0xe6, 0);
        draw_text(s_Import_0071a27c, 0x32, 0x104, 0);
        draw_text(s_Animate_0071a284, 0x32, 0x122, 0);
        break;
    }
}
