// MATCH: exact
// Oracle function at virtual address 0x005272f0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memcpy
#undef strcpy
#undef strlen
#include "window.h"
#include "car.h"

extern int network_player;
extern int network_players;
extern int network_mode;
extern char DAT_00661140;
extern char DAT_0066d270;
extern int DAT_0066d3ac;
extern short race_view_on;
extern int DAT_00695f00;
int restore_window(int window);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int draw_pit_stops_page(void);
int show_car_out_panel(void);
unsigned int FUN_00528050(void);
int memcpy();
int strcpy();
int strlen();

void FUN_005272f0(void)
{
    struct frame {
        int count;
        int i;
        unsigned char data;
        char local_21f [523];
        size_t size;
        char *local_10;
        int team;
        int local_8;
    } f;

    f.local_8 = FUN_00528050();
    if (((f.local_8 == 0) || (race_view_on == 0))) goto function_end;
    if ((((int)DAT_00695f00 == (int)draw_pit_stops_page) || (windows[0].page_draw == (int)draw_pit_stops_page))) goto function_end;
    {
        if ((network_mode != 0) && (network_player == 0)) {
            for (f.team = 1; f.team < ((int)network_players + (int)sizeof(char) - 1); f.team = f.team + 1) {
                f.i = 0;
                f.size = 0xc;
                f.local_10 = f.local_21f;
                f.count = 0;
                f.data = (unsigned char)f.local_8;
                for (f.i = 0; f.i < (int)(unsigned int)f.data; f.i = f.i + 1) {
                    if (cars[*(int *)(&DAT_0066d270 + f.i * 0xc)].team ==
                        f.team) {
                        memcpy(f.local_10, &DAT_0066d270 + f.i * 0xc, f.size);
                        f.local_10 = f.local_10 + f.size;
                        f.count = f.count + 1;
                    }
                }
                strcpy(f.local_10, &DAT_00661140);
                f.local_10 = f.local_10 + strlen(&DAT_00661140) + 1;
                if (f.count != 0) {
                    send_packet(0x3c, 0, 0xfd, 0, &f.data, (int)f.local_10 - (int)&f.data);
                }
            }
        }
        restore_window(0);
        DAT_0066d3ac = 0;
        show_car_out_panel();
    }
function_end:
    ;
}
