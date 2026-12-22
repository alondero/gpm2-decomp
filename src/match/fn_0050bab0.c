// MATCH: exact
// Oracle function at virtual address 0x0050bab0.

extern int network_mode;
extern unsigned char session_type;
extern int active_control;
void play_music();
void disable_control();
void stop_page_timer();
void start_page_timer();
int FUN_0050b920();
void FUN_0050bca0();
void FUN_00507f90();
void FUN_00523150();

void FUN_0050bab0()
{
    if (active_control == 0) {
    } else {
        if (session_type == 5) {
            play_music(0x30, 0);
            disable_control(0);
            disable_control(1);
            stop_page_timer();
            start_page_timer(FUN_0050b920, 8);
        } else {
            FUN_0050bca0();
            FUN_00507f90(0x5dc);
            if (network_mode != 0 && network_mode == 2) {
                FUN_00523150();
            }
        }
    }
}
