// MATCH: exact
// Oracle function at virtual address 0x004a8080.

extern unsigned int network_mode;
extern unsigned char session_type;
extern unsigned int active_control;
extern char s_dumgame_pcx_00718bd0[];
int FUN_004076a0(void);
int stop_page_timer(void);
int load_backdrop(char *name, unsigned int flags);
int free_track_pictures(void);
int FUN_004a80f0(void);
int FUN_004b3430(void);
int FUN_004b82a0(void);
int FUN_00538980(int param_1);

void scrutineering_page_action(void)
{
    if (active_control != 0) {
        FUN_004b3430();
        FUN_004076a0();
        stop_page_timer();
        load_backdrop(s_dumgame_pcx_00718bd0, 0x104);
        session_type = 0;
        FUN_004a80f0();
        FUN_004b82a0();
        free_track_pictures();
        if (network_mode != 0) {
            FUN_00538980(0);
        }
    }
}
