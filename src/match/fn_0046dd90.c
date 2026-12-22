// MATCH: exact
// Oracle function at virtual address 0x0046dd90.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "part.h"
#include "chassis.h"
#include "team.h"

extern unsigned char newest_legal_part;
extern unsigned char DAT_0069f16c;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned int fit_part(int team, int seat, int component, int part, int show_picture);
unsigned int take_spare_parts(int team, int work);
int send_fitted_parts(int team, int seat);
unsigned int can_refit_car(int team, int work, unsigned int amount);
int reload_part_pictures(void);
unsigned char * money_text(unsigned int amount);
unsigned int part_can_be_changed(unsigned int team, unsigned int seat, int component);
int sprintf();

void replace_worn_parts(int team, int seat, int first_component, int end_component)
{
    struct frame {
        int cached_title;
        int cached_format;
        int component;
        int amount;
        int work;
        int part;
        char text [200];
    } f;

    f.amount = 0;
    f.work = 0;
    for (f.component = first_component; f.component < end_component; f.component = f.component + 1) {
        if ((part_can_be_changed(team, seat, f.component) != 0) &&
            (chassis[team][seat].condition[f.component] != 100)) {
            f.part = fitted_part(team, seat, f.component, 0, 2);
            f.amount = f.amount + parts[f.component * 0x10 + f.part].cost;
            f.work = f.work + 10;
        }
    }
    if (can_refit_car(team, f.work, f.amount) != 0) {
        LoadStringA(app_instance, 0x26fc, &text_buffer, 0xff);
        f.cached_format = (int)&text_buffer;
        sprintf(f.text, (char *)f.cached_format, money_text(f.amount));
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        f.cached_title = (int)&title_buffer;
        if (show_message(main_window, f.text, (char *)f.cached_title, 1) == 1) {
            for (f.component = first_component; f.component < end_component; f.component = f.component + 1) {
                if ((part_can_be_changed(team, seat, f.component) != 0) &&
                    (chassis[team][seat].condition[f.component] != 100)) {
                    f.part = fitted_part(team, seat, f.component, 0, 2);
                    if (fit_part(team, seat, f.component, f.part, 0) == 0) {
                        if (take_spare_parts(team, (int)(unsigned char)(&DAT_0069f16c + (team * 0x39e * 4 + (&f.part)[0]))[f.component * 0x10]) != 0) {
                            fit_part(team, seat, f.component, (int)(unsigned char)((char *)&teams[team].part_owned[0][(int)(char)(&newest_legal_part)[f.component]])[f.component * 0x10], 0);
                        }
                    }
                }
            }
            send_fitted_parts(team, seat);
            close_panel(4);
            reload_part_pictures();
        }
    }
}
