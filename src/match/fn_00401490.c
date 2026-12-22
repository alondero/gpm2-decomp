// MATCH: exact
// Oracle function at virtual address 0x00401490.

extern int main_picture_file;
extern int memory_dc;
extern int DAT_00715054;
int save_file();
int stop_page_timer();
int resume_page_timer();
int FUN_00408210();
int stop_time_limit();
int FUN_0044dee0();
int free_memory_dc();
int free_track_pictures();
int free_race_cars();
int stop_wave();
int FUN_004f4ae0();
int FUN_00504d70();

void FUN_00401490(void)
{
    stop_wave();
    stop_page_timer();
    resume_page_timer();
    stop_time_limit();
    FUN_004f4ae0();
    FUN_00504d70();
    save_file("scr_cfg.scg", &main_picture_file, 0x76);
    free_track_pictures();
    free_race_cars();
    if (memory_dc != 0) {
        free_memory_dc(memory_dc);
    }
    if (DAT_00715054 != 0) {
        FUN_0044dee0(0);
    }
    FUN_00408210();
}
