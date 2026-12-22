// MATCH: exact
// Oracle function at virtual address 0x004815c0.

extern char page_background;
extern short track_number;
extern char s_tracks_track_d_pcx_007187dc[];
extern char s_tracks_track_da_pcx_007187f0[];
extern char s_tracks_track_da_pcx_00718818[];
extern char s_tracks_trakbase_pcx_00718804[];
extern char s_tracks_trakbase_pcx_0071882c[];
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int keep_track_picture(void);
int sprintf();

void load_track_picture(int show)
{
    char name [200];

    sprintf(name, s_tracks_track_d_pcx_007187dc, (int)track_number);
    load_backdrop(name, 0x14);
    keep_track_picture();
    if (show != 0) {
        sprintf(name, s_tracks_track_da_pcx_007187f0, (int)track_number);
        load_backdrop(name, 4);
        load_backdrop(s_tracks_trakbase_pcx_00718804, 0x34);
        save_screen();
    }
    else {
        sprintf(name, s_tracks_track_da_pcx_00718818, (int)track_number);
        load_backdrop(name, 0x14);
        load_backdrop(s_tracks_trakbase_pcx_0071882c, 0x34);
        save_screen();
    }
    page_background = 0x12;
}
