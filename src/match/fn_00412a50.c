// MATCH: exact
// Oracle function at virtual address 0x00412a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int control_pictures;
extern short player_team;
extern char text_colour;
extern int DAT_006e8b04;
extern int page_button_pictures;
extern char DAT_006e9328;
extern char s_persbutt_edy_00715ca8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00413200(void);
int FUN_0041a990(void);
int FUN_0041b090(void);

void FUN_00412a50(unsigned int param_1)
{
    text_colour = 0xb;
    control_pictures = page_button_pictures;
    load_file(s_persbutt_edy_00715ca8, control_pictures, 0x6720);
    switch(param_1) {
    case 0:
        DAT_006e9328 = 4;
        FUN_0041b090();
        break;
    case 1:
        DAT_006e9328 = 5;
        FUN_0041b090();
        break;
    case 2:
        DAT_006e9328 = 6;
        FUN_0041b090();
        break;
    case 3:
        DAT_006e9328 = 7;
        FUN_0041b090();
        break;
    case 4:
        DAT_006e8b04 = (int)player_team;
        DAT_006e9328 = 8;
        FUN_00413200();
        break;
    case 5:
        FUN_0041a990();
        break;
    }
}
