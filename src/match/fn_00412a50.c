// MATCH: exact
// Oracle function at virtual address 0x00412a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int control_pictures;
extern short player_team;
extern char text_colour;
extern int page_subject;
extern int page_button_pictures;
extern char staff_kind;
extern char s_persbutt_edy_00715ca8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int load_team_drivers_page(void);
int show_injured_drivers_page(void);
int show_staff_page(void);

void FUN_00412a50(unsigned int param_1)
{
    text_colour = 0xb;
    control_pictures = page_button_pictures;
    load_file(s_persbutt_edy_00715ca8, control_pictures, 0x6720);
    switch(param_1) {
    case 0:
        staff_kind = 4;
        show_staff_page();
        break;
    case 1:
        staff_kind = 5;
        show_staff_page();
        break;
    case 2:
        staff_kind = 6;
        show_staff_page();
        break;
    case 3:
        staff_kind = 7;
        show_staff_page();
        break;
    case 4:
        page_subject = (int)player_team;
        staff_kind = 8;
        load_team_drivers_page();
        break;
    case 5:
        show_injured_drivers_page();
        break;
    }
}
