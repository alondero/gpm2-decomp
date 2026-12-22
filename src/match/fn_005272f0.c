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
int restore_window(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int draw_pit_stops_page(void);
int show_car_out_panel(void);
unsigned int FUN_00528050(void);
int memcpy();
int strcpy();
int strlen();

void FUN_005272f0(void)
{
    struct frame {
        int local_228;
        int local_224;
        unsigned char local_220;
        char local_21f [523];
        size_t local_14;
        char *local_10;
        int local_c;
        int local_8;
    } f;

    f.local_8 = FUN_00528050();
    if (((f.local_8 == 0) || (race_view_on == 0))) goto function_end;
    if ((((int)DAT_00695f00 == (int)draw_pit_stops_page) || (windows[0].page_draw == (int)draw_pit_stops_page))) goto function_end;
    {
        if ((network_mode != 0) && (network_player == 0)) {
            for (f.local_c = 1; f.local_c < ((int)network_players + (int)sizeof(char) - 1); f.local_c = f.local_c + 1) {
                f.local_224 = 0;
                f.local_14 = 0xc;
                f.local_10 = f.local_21f;
                f.local_228 = 0;
                f.local_220 = (unsigned char)f.local_8;
                for (f.local_224 = 0; f.local_224 < (int)(unsigned int)f.local_220; f.local_224 = f.local_224 + 1) {
                    if (cars[*(int *)(&DAT_0066d270 + f.local_224 * 0xc)].team ==
                        f.local_c) {
                        memcpy(f.local_10, &DAT_0066d270 + f.local_224 * 0xc, f.local_14);
                        f.local_10 = f.local_10 + f.local_14;
                        f.local_228 = f.local_228 + 1;
                    }
                }
                strcpy(f.local_10, &DAT_00661140);
                f.local_10 = f.local_10 + strlen(&DAT_00661140) + 1;
                if (f.local_228 != 0) {
                    send_packet(0x3c, 0, 0xfd, 0, &f.local_220, (int)f.local_10 - (int)&f.local_220);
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
