// MATCH: exact
// Oracle function at virtual address 0x005122f0.

#include "car.h"
#include "team.h"

extern short DAT_0066d26a;
extern char team_names;
extern char DAT_0071bf00;
int draw_panel_text();
unsigned char * driver_name(int param_1);
unsigned int FUN_00511610();
int FUN_00527180(int param_1);
int qsort();
int sprintf();

void FUN_005122f0(void)
{
    struct frame {
        int index;
        unsigned char records [236];
        int y;
        int count;
        int x;
        char text [8];
        int row;
    } f;

    f.index = 0;
    f.count = 0;
    f.y = 0x24;
    f.x = 0x17;
    for (; f.index < DAT_0066d26a; f.index = f.index + 1) {
        if ((cars[f.index].status < 8) && (f.index >= 0)) {
            *(unsigned int *)(f.records + f.count * 6) = FUN_00527180(f.index);
            f.records[f.count * 6 + 4] = (unsigned char)f.index;
            f.count = f.count + 1;
        }
    }
    qsort(f.records, f.count, 6, (void *)FUN_00511610);
    for (f.row = 0; f.row < f.count; f.row = f.row + 1) {
        f.index = (unsigned int)f.records[f.row * 6 + 4];
        sprintf(f.text, &DAT_0071bf00, FUN_00527180(f.index));
        draw_panel_text(f.text, f.x, f.y, 0, 0xb);
        draw_panel_text(driver_name((int)cars[f.index].driver), f.x + 0x19,
            f.y, 0, 0xdc);
        draw_panel_text(&team_names +
            (unsigned int)teams[cars[f.index].team].name * 0x14,
            f.x + 0x8c, f.y, 0, 0xb);
        f.y = f.y + 0x10;
        if (f.y >= 0x119) {
            f.x = 0xf0;
            f.y = 0x24;
        }
    }
}
