// MATCH: exact
// Oracle function at virtual address 0x0052fb30.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "car.h"
#include "team.h"

extern unsigned int network_mode;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int book_payment(unsigned int param_1, int param_2, int param_3);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
int FUN_00531b40(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int rand();

unsigned int FUN_0052fb30(int param_1, UINT param_2)
{
    int pp;
    int mm;
    int jj;
    int ww;
    unsigned char local_8 [4];

    if ((FUN_004a8dd0((int)cars[param_1].team,
        cars[param_1].seat, local_8) == 0 &&
        (10000 < (unsigned int)teams[cars[param_1].team].cash)
        ) && ((rand() * 3) / 0x7fff == 0)) {
        if (teams[cars[param_1].team].control == 1) {
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
                pp = (int)&title_buffer;
                LoadStringA(app_instance, param_2, &text_buffer, 0xff);
                mm = (int)&text_buffer;
                FUN_00531b40((int)cars[param_1].team, main_window,
                    mm, pp, 0);
            }
            else {
                LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
                jj = (int)&title_buffer;
                LoadStringA(app_instance, param_2, &text_buffer, 0xff);
                ww = (int)&text_buffer;
                show_message(main_window, ww, jj, 0);
            }
            book_payment((int)cars[param_1].team, 0x18, 10000);
        }
        return 0;
    }
    else {
        return 1;
    }
}
