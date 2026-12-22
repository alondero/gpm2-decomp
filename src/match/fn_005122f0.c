// MATCH: exact
// Oracle function at virtual address 0x005122f0.

#include "car.h"
#include "team.h"

extern short car_count;
extern char team_names;
extern char DAT_0071bf00;
int draw_panel_text();
unsigned char * driver_name(int driver);
unsigned int compare_unsigned();
int car_number(int car);
int qsort();
int sprintf();

void draw_car_numbers_panel(void)
{
    int i;
    int the_count;
    int index_8;
    int the_row;
    int n;
    char the_text[8];
    unsigned char the_records[236];

    index_8 = 0;
    the_count = 0;
    n = 0x24;
    i = 0x17;
    for (; index_8 < car_count; index_8 = index_8 + 1) {
        if ((cars[index_8].status < 8) && (index_8 >= 0)) {
            *(unsigned int *)(the_records + the_count * 6) = car_number(index_8);
            the_records[the_count * 6 + 4] = (unsigned char)index_8;
            the_count = the_count + 1;
        }
    }
    qsort(the_records, the_count, 6, (void *)compare_unsigned);
    for (the_row = 0; the_row < the_count; the_row = the_row + 1) {
        index_8 = (unsigned int)the_records[the_row * 6 + 4];
        sprintf(the_text, &DAT_0071bf00, car_number(index_8));
        draw_panel_text(the_text, i, n, 0, 0xb);
        draw_panel_text(driver_name((int)cars[index_8].driver), i + 0x19,
            n, 0, 0xdc);
        draw_panel_text(&team_names +
            (unsigned int)teams[cars[index_8].team].name * 0x14,
            i + 0x8c, n, 0, 0xb);
        n = n + 0x10;
        if (n >= 0x119) {
            i = 0xf0;
            n = 0x24;
        }
    }
}
