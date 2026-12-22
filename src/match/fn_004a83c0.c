// MATCH: exact
// Oracle function at virtual address 0x004a83c0.

extern int unused_0;
extern int unused_1;
extern short track_path_points;
extern int track_write_start;
extern int track_write_point;
extern char track_path[];
extern int saved_screen;
extern char file_name_buffer[];
extern int framebuffer;
extern short track_number;
struct block_19 { char bytes[19]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int save_file();
extern int ask_amount();
extern int ask_file_name();
extern int refresh_area();
extern int sprintf();
extern int strcpy();

void FUN_004a83c0(void)
{
    char the_text[32];
    int y;
    int y_4;
    int y_3;
    int x_3;
    int x_2;
    int local_c_g;
    int p;
    int x;
    int local_4_l;

    *(struct block_19 *)the_text = *(struct block_19 *)"tracks\\track15.trk";
    memset(((the_text + 0x13)), 0, 0xb);
    track_write_point = (int)track_path;
    track_write_start = track_write_point;
    track_write_point += 4;
    x = ask_amount(x, 0x27e, 1);
    x_2 = x;
    y = ask_amount(y, 0x1cc, 1);
    y_3 = y;
    x_3 = ask_amount(x, 0x27e, 1);
    y_4 = ask_amount(y, 0x1cc, 1);
    track_path_points = 0;
    *(short *)(track_write_point) = x;
    track_write_point += 2;
    *(short *)(track_write_point) = y;
    track_write_point += 2;
    do {
        do {
            for (local_4_l = -1; local_4_l < 2; local_4_l++) {
                for (p = -1; p < 2; p++) {
                    local_c_g = (((&p)[0] + 0) + y) * 0x280 + (int)((unsigned int)local_4_l + x);
                    if (((*(unsigned char *)(local_c_g + saved_screen) >= 0x60 && *(unsigned char *)(local_c_g + saved_screen) <= 0x6d) || *(unsigned char *)(local_c_g + saved_screen) == 0x70 || *(unsigned char *)(local_c_g + saved_screen) == 0x71 || *(unsigned char *)(local_c_g + saved_screen) == 0x72 || *(unsigned char *)(local_c_g + saved_screen) == 0x73 ? 1 : 0) && (local_4_l != 0 || p != 0) && (local_4_l + x != x_3 || p + y != y_4)) {
                        x_3 = x;
                        y_4 = y;
                        x += local_4_l;
                        y += p;
                        p = 3;
                        local_4_l = p;
                        *(short *)(track_write_point) = x;
                        track_write_point += 2;
                        *(short *)(track_write_point) = y;
                        track_write_point += 2;
                        track_path_points++;
                        local_c_g = y * 0x280 + x;
                        *(char *)(local_c_g + saved_screen) = 0x10;
                        *(char *)(local_c_g + framebuffer) = 0xb;
                        refresh_area(x, y, 2, 2);
                    }
                }
            }
        } while (x_2 != x);
    } while (y_3 != y);
    *(short *)(track_write_start) = track_path_points - 2;
    sprintf((int)the_text, "tracks\\track%d.trk", track_number);
    strcpy((int)file_name_buffer, (int)the_text);
    ask_file_name(0);
    save_file((int)file_name_buffer, track_write_start, track_write_point - track_write_start >> 1 << 1);
}
