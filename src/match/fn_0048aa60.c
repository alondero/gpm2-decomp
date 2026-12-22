// MATCH: exact
// Oracle function at virtual address 0x0048aa60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short follow_colour;
extern short track_path_points;
extern short *track_write_point;
extern unsigned int saved_screen;
extern unsigned int framebuffer;
int refresh_area(int x, int y, int width, int height);

#define CELL_OK(v) ((((v) >= 0x60) && ((v) <= 0x6d)) || (((v) == 0x70) || (((v) == 0x71) || (((v) == 0x72) || ((v) == 0x73)))))

void follow_track_line(unsigned int x, unsigned int y)
{
    int this_flag1;
    int this_flag6;
    int this_flag2;
    int this_flag8;
    int this_flag4;
    int this_flag9;
    int this_flag5;
    int local_8;
    int this_flag3;
    int this_flag7;

    if (!((((x < 400) && (2 < x)) && (2 < y)) && (y < 400))) {
    }
    else {
        local_8 = y * 0x280 + x;
        follow_colour = (unsigned short)*(unsigned char *)(local_8 + saved_screen);
        if (CELL_OK(follow_colour)) {
            this_flag1 = 1;
        }
        else {
            this_flag1 = 0;
        }
        if (this_flag1) {
            *(unsigned char *)(local_8 + saved_screen) = 0x10;
            *(unsigned char *)(local_8 + framebuffer) = 0xff;
            refresh_area(x, y, x + 2, y + 2);
            *track_write_point = (unsigned short)x;
            track_write_point = track_write_point + 1;
            *track_write_point = (unsigned short)y;
            track_write_point = track_write_point + 1;
            track_path_points++;
        }
        if (CELL_OK(*(unsigned char *)(local_8 - 1 + saved_screen))) {
            this_flag2 = 1;
        }
        else {
            this_flag2 = 0;
        }
        if (this_flag2) {
            follow_track_line(x - 1, y);
        }
        if (CELL_OK(*(unsigned char *)(local_8 + 1 + saved_screen))) {
            this_flag3 = 1;
        }
        else {
            this_flag3 = 0;
        }
        if (this_flag3) {
            follow_track_line(x + 1, y);
        }
        if (CELL_OK(*(unsigned char *)(local_8 - 0x280 + saved_screen))) {
            this_flag4 = 1;
        }
        else {
            this_flag4 = 0;
        }
        if (this_flag4) {
            follow_track_line(x, y - 1);
        }
        if (CELL_OK(*(unsigned char *)(local_8 + 0x280 + saved_screen))) {
            this_flag5 = 1;
        }
        else {
            this_flag5 = 0;
        }
        if (this_flag5) {
            follow_track_line(x, y + 1);
        }
        if (CELL_OK(*(unsigned char *)(local_8 - 0x281 + saved_screen))) {
            this_flag6 = 1;
        }
        else {
            this_flag6 = 0;
        }
        if (this_flag6) {
            follow_track_line(x - 1, y - 1);
        }
        if (CELL_OK(*(unsigned char *)(local_8 + 0x281 + saved_screen))) {
            this_flag7 = 1;
        }
        else {
            this_flag7 = 0;
        }
        if (this_flag7) {
            follow_track_line(x + 1, y + 1);
        }
        if (CELL_OK(*(unsigned char *)(local_8 - 0x27f + saved_screen))) {
            this_flag8 = 1;
        }
        else {
            this_flag8 = 0;
        }
        if (this_flag8) {
            follow_track_line(x + 1, y - 1);
        }
        if (CELL_OK(*(unsigned char *)(local_8 + 0x27f + saved_screen))) {
            this_flag9 = 1;
        }
        else {
            this_flag9 = 0;
        }
        if (this_flag9) {
            follow_track_line(x - 1, y + 1);
        }
    }
}
