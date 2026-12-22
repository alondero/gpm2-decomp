// MATCH: exact
// Oracle function at virtual address 0x004a39e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"

extern char grid_slots;
extern short track_path;
extern char track_path_y;
extern char file_name_buffer;
extern short track_number;
extern char s_tracks_track_d_ttd_00718a88[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
int ask_file_name(void);
int show_page(unsigned int flags);
unsigned int point_beside_car(int car, int offset);
int sprintf();
int strcpy();

void save_or_load_grid(int param_1)
{
    int this_dead_constant;
    int the_packed_index;
    char text_5[40];
    int the_unpack_index;
    int row_o;
    int the_helper_result;
    int the_count;

    row_o = 0;
    the_count = 3;
    the_packed_index = 0x82;
    this_dead_constant = 0x12;
    this_dead_constant = 0x104;
    sprintf(text_5, s_tracks_track_d_ttd_00718a88, (int)track_number);
    if ((param_1 == 1) || (param_1 == 2)) {
        the_count = 0x1a;
        the_packed_index = 0;
    }
    the_unpack_index = the_packed_index;
    for (; row_o < the_count; row_o = row_o + 1) {
        the_helper_result = point_beside_car(row_o, (int)cars[row_o].lane_offset);
        *(unsigned short *)(&grid_slots + the_packed_index * 2) =
            cars[row_o].track_position;
        the_packed_index = the_packed_index + 1;
        *(unsigned short *)(&grid_slots + the_packed_index * 2) =
            cars[row_o].x;
        the_packed_index = the_packed_index + 1;
        *(unsigned short *)(&grid_slots + the_packed_index * 2) =
            cars[row_o].y;
        the_packed_index = the_packed_index + 1;
        *(unsigned short *)(&grid_slots + the_packed_index * 2) =
            cars[row_o].heading;
        the_packed_index = the_packed_index + 1;
        *(unsigned short *)(&grid_slots + the_packed_index * 2) =
            cars[row_o].lane_offset;
        the_packed_index = the_packed_index + 1;
    }
    strcpy(&file_name_buffer, text_5);
    ask_file_name(0);
    if ((param_1 == 2) || (param_1 == 4)) {
        save_file(&file_name_buffer, &grid_slots, 0x140);
    }
    else {
        load_file(&file_name_buffer, &grid_slots, 0x140);
    }
    if ((param_1 == 1) || (param_1 == 3)) {
        for (row_o = 0; row_o < the_count; row_o = row_o + 1) {
            cars[row_o].track_position =
                *(unsigned short *)(&grid_slots + the_unpack_index * 2);
            the_unpack_index = the_unpack_index + 1;
            cars[row_o].x =
                (&track_path)[cars[row_o].track_position];
            cars[row_o].y =
                *(unsigned short *)(&track_path_y + cars[row_o].track_position * 2);
            the_unpack_index = the_unpack_index + 2;
            cars[row_o].heading =
                *(unsigned short *)(&grid_slots + the_unpack_index * 2);
            the_unpack_index = the_unpack_index + 1;
            cars[row_o].lane_offset =
                *(unsigned short *)(&grid_slots + the_unpack_index * 2);
            the_unpack_index = the_unpack_index + 1;
        }
    }
    show_page(0);
}
