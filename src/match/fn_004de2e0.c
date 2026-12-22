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
extern int FUN_004de6b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

int send_mail(int team, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int count;
        int count_2;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.count_2 = 0;
    if (*(short *)(mail_count + team * 2) == 0x46) {
        return 1;
    }
    if (teams[team].control != 1 && teams[team].control != 5) {
        return 0;
    }
    _f.local_8 = (int)&param_4;
    do {
        _f.local_8 += 4;
        _f.local_4 = *(int *)(_f.local_8 - 4);
        ((int *)(mail[team][*(short *)(mail_count + team * 2)].values))[_f.count_2] = _f.local_4;
        _f.count_2++;
    } while (_f.local_4 != -1 && (unsigned int)_f.count_2 < 0xa);
LAB_004de3c6:
    ;
    _f.local_8 = 0;
    mail[team][*(short *)(mail_count + team * 2)].kind = param_3;
    (*(short *)(mail_count + team * 2))++;
    if (*(short *)(mail_count + team * 2) == 0x46) {
        LoadStringA(app_instance, 0x101e, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x101d, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        if (show_message(main_window, _f.text, _f.title, 0x34) == 6) {
            _f.count = 0;
            goto LAB_004de4bb;
        LAB_004de48f:
            ;
            ((short (*)[21])(mail[team]))[_f.count][0] = 0xffff;
            _f.count++;
        LAB_004de4bb:
            ;
            if (_f.count < 0x14) {
                goto LAB_004de48f;
            }
            FUN_004de6b0(team);
        }
        else {
            return 1;
        }
    }
    return 0;
}
