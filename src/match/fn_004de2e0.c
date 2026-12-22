// MATCH: exact
// Oracle function at virtual address 0x004de2e0.

#include "mail.h"
#include "team.h"

extern char mail_count[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
extern int remove_deleted_mail();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

int send_mail(int team, int param_2, int param_3, int param_4)
{
    int this_count;
    int the_title;
    int the_text;
    int count;
    int local_8;
    int local_12;

    count = 0;
    if (*(short *)(mail_count + team * 2) == 0x46) {
        return 1;
    }
    if (teams[team].control != 1 && teams[team].control != 5) {
        return 0;
    }
    local_8 = (int)&param_4;
    do {
        local_8 += 4;
        local_12 = *(int *)(local_8 - 4);
        ((int *)(mail[team][*(short *)(mail_count + team * 2)].values))[count] = local_12;
        count++;
    } while (local_12 != -1 && (unsigned int)count < 0xa);
LAB_004de3c6:
    ;
    local_8 = 0;
    mail[team][*(short *)(mail_count + team * 2)].kind = param_3;
    (*(short *)(mail_count + team * 2))++;
    if (*(short *)(mail_count + team * 2) == 0x46) {
        LoadStringA(app_instance, 0x101e, (int)title_buffer, 0xff);
        the_title = (int)title_buffer;
        LoadStringA(app_instance, 0x101d, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        if (show_message(main_window, the_text, the_title, 0x34) == 6) {
            this_count = 0;
            goto LAB_004de4bb;
        LAB_004de48f:
            ;
            ((short (*)[21])(mail[team]))[this_count][0] = 0xffff;
            this_count++;
        LAB_004de4bb:
            ;
            if (this_count < 0x14) {
                goto LAB_004de48f;
            }
            remove_deleted_mail(team);
        }
        else {
            return 1;
        }
    }
    return 0;
}
