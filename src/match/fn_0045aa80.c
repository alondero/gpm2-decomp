// MATCH: exact
// Oracle function at virtual address 0x0045aa80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "rules.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int marked_part;
extern int page_choice_3;
extern char tick_cross_pictures;
extern short player_team;
extern int graphics_buffer;
extern int part_shelf_y[];
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void draw_shelf_part(unsigned int place)
{
    int j;
    int the_cache;
    unsigned int frame_colour;
    unsigned int part_owned_2;
    unsigned char local_1[216];
    int k;
    unsigned char the_offset_y[16];
    unsigned int shade_2;

    local_1[0] = 3;
    local_1[1] = 3;
    local_1[2] = 3;
    local_1[3] = 3;
    local_1[4] = 4;
    local_1[5] = 4;
    local_1[6] = 4;
    local_1[7] = 4;
    local_1[8] = 4;
    local_1[9] = 4;
    local_1[10] = 4;
    local_1[0xb] = 4;
    local_1[0xc] = 4;
    local_1[0xd] = 4;
    local_1[0xe] = 4;
    local_1[0xf] = 4;
    the_offset_y[0] = 4;
    the_offset_y[1] = 4;
    the_offset_y[2] = 4;
    the_offset_y[3] = 4;
    the_offset_y[4] = 5;
    the_offset_y[5] = 5;
    the_offset_y[6] = 5;
    the_offset_y[7] = 5;
    the_offset_y[8] = 6;
    the_offset_y[9] = 6;
    the_offset_y[10] = 6;
    the_offset_y[0xb] = 6;
    the_offset_y[0xc] = 6;
    the_offset_y[0xd] = 6;
    the_offset_y[0xe] = 6;
    the_offset_y[0xf] = 6;
    the_cache = marked_part;
    sprintf((char *)(local_1 + 0x10), "part\\part%d.edy", page_choice_3);
    part_owned_2 = (unsigned int)teams[0].part_owned[page_choice_3][(player_team * 0xe78 + place)];
    if ((int)place >= 0x10) {
    }
    else {
        load_file_block(local_1 + 0x10, graphics_buffer, 0x14a0, part_owned_2);
        if (marked_part == place) {
            frame_colour = 0xb;
            shade_2 = 0;
        }
        else {
            frame_colour = 10;
            shade_2 = 0x700;
        }
        k = (*(&part_shelf_y[0] + ((int)place >> 2))) + (unsigned int)the_offset_y[place];
        j = (unsigned int)local_1[place] + (place & 3) * 0x45 + 0xb6;
        draw_see_through_picture(0, j, k, 0x3c, 0x2c, graphics_buffer, shade_2);
        draw_bevel(j, k, j + 0x3c, k + 0x2c, frame_colour, frame_colour, 0);
        if ((int)rules.newest_legal_part[page_choice_3] < (int)place) {
            draw_picture(2, j + 0xf, k + 9, 0x28, 0x24, &tick_cross_pictures);
        }
        show_area(j, k, 0x3d, 0x2d);
    }
}
