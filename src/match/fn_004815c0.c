// MATCH: exact
// Oracle function at virtual address 0x004815c0.

extern char DAT_00715080;
extern short track_number;
extern char s_tracks_track_d_pcx_007187dc[];
extern char s_tracks_track_da_pcx_007187f0[];
extern char s_tracks_track_da_pcx_00718818[];
extern char s_tracks_trakbase_pcx_00718804[];
extern char s_tracks_trakbase_pcx_0071882c[];
int load_backdrop(char *param_1, unsigned int param_2);
int save_screen(void);
int FUN_00412720(void);
int sprintf();

void FUN_004815c0(int param_1)
{
    char local_cc [200];

    sprintf(local_cc, s_tracks_track_d_pcx_007187dc, (int)track_number);
    load_backdrop(local_cc, 0x14);
    FUN_00412720();
    if (param_1 != 0) {
        sprintf(local_cc, s_tracks_track_da_pcx_007187f0, (int)track_number);
        load_backdrop(local_cc, 4);
        load_backdrop(s_tracks_trakbase_pcx_00718804, 0x34);
        save_screen();
    }
    else {
        sprintf(local_cc, s_tracks_track_da_pcx_00718818, (int)track_number);
        load_backdrop(local_cc, 0x14);
        load_backdrop(s_tracks_trakbase_pcx_0071882c, 0x34);
        save_screen();
    }
    DAT_00715080 = 0x12;
}
