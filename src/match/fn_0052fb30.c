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
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int book_payment(unsigned int team, int item, int amount);
int car_is_legal(int team, int seat, unsigned int *problems);
int send_plain_race_text(unsigned int target, unsigned int handle, unsigned int first, unsigned int second, unsigned int flags);
int rand();

unsigned int car_passes_check(int car, UINT string_id)
{
    int the_title;
    int text;
    int title;
    int the_text;
    unsigned char problems [4];

    if ((car_is_legal((int)cars[car].team,
        cars[car].seat, problems) == 0 &&
        (10000 < (unsigned int)teams[cars[car].team].cash)
        ) && ((rand() * 3) / 0x7fff == 0)) {
        if (teams[cars[car].team].control == 1) {
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
                the_title = (int)&title_buffer;
                LoadStringA(app_instance, string_id, &text_buffer, 0xff);
                text = (int)&text_buffer;
                send_plain_race_text((int)cars[car].team, main_window,
                    text, the_title, 0);
            }
            else {
                LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
                title = (int)&title_buffer;
                LoadStringA(app_instance, string_id, &text_buffer, 0xff);
                the_text = (int)&text_buffer;
                show_message(main_window, the_text, title, 0);
            }
            book_payment((int)cars[car].team, 0x18, 10000);
        }
        return 0;
    }
    else {
        return 1;
    }
}
