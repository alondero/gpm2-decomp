// MATCH: exact
// Oracle function at virtual address 0x004a8080.

extern unsigned int network_mode;
extern unsigned char session_type;
extern unsigned int active_control;
extern char s_dumgame_pcx_00718bd0[];
int cancel_delayed_call(void);
int stop_page_timer(void);
int load_backdrop(char *name, unsigned int flags);
int free_track_pictures(void);
int apply_car_incidents(void);
int stop_waiting_for_music(void);
int finish_race(void);
int start_link_poll_timer(int fast);

void scrutineering_page_action(void)
{
    if (active_control != 0) {
        stop_waiting_for_music();
        cancel_delayed_call();
        stop_page_timer();
        load_backdrop(s_dumgame_pcx_00718bd0, 0x104);
        session_type = 0;
        apply_car_incidents();
        finish_race();
        free_track_pictures();
        if (network_mode != 0) {
            start_link_poll_timer(0);
        }
    }
}
