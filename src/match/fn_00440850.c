// MATCH: exact
// Oracle function at virtual address 0x00440850.

#include "staff.h"
#include "team.h"

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069df01;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int panel_x;
extern unsigned char *PTR_s_Fair_0071cd30;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00440850(int param_1, int param_2)
{
    struct {
        int height;
        int iVar1;
        unsigned char *local_c;
        unsigned char *local_8;
    } s;

    s.height = 0x14;
    switch(DAT_0069c998) {
    case 1:
        s.local_8 = &team_names +
            (unsigned int)teams[(char)designers[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)designers[param_1].ability];
        break;
    case 2:
        s.local_8 = &team_names +
            (unsigned int)teams[(char)engineers[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)engineers[param_1].ability];
        break;
    case 3:
        s.local_8 = &team_names +
            (unsigned int)teams[(char)mechanics[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)mechanics[param_1].ability];
        break;
    case 4:
        s.local_8 = &team_names +
            (unsigned int)teams[(char)commercial_managers[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)commercial_managers[param_1].ability];
        break;
    case 5:
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_0069df01)[param_1 * 0x20]];
        break;
    }
    text_colour = 0xb;
    s.iVar1 = s.height * param_1 + 0x4f;
    if (DAT_0069c998 != 5) {
        draw_text(s.local_8, panel_x + 200, s.iVar1, 0);
        draw_text(s.local_c, 0x15d, s.iVar1, 0);
    }
    else {
        draw_text(s.local_c, 0x1c1, s.iVar1, 0);
    }
    draw_line(DAT_006e57a4, s.iVar1 + 0x10, DAT_006e57ac, s.iVar1 + 0x10, 0xe);
    if (param_2 != 0) {
        show_area(0x15d, s.iVar1, 200, s.height);
    }
}
