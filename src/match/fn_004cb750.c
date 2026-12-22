// MATCH: exact
// Oracle function at virtual address 0x004cb750.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern int stand_in_drivers;
extern int ended_contracts;
extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern int app_instance;
unsigned char * driver_name(int driver);
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
char * trim_name(char *name, char *trimmed);
int sprintf();

void show_contract_changes(void)
{
    struct head_frame {
        char *title;
        char *format;
        char *title_2;
        char *title_3;
        char *format_2;
        int driver;
    } ww;
    int c;
    struct mid_frame {
        unsigned char trimmed [132];
        int local_19c;
        UINT string_id;
        int *local_194;
    } mm;
    char text_9 [400];
    mm.local_194 = &ended_contracts + 1;
    for (c = 0; c < ended_contracts; c = c + 1) {
        mm.local_19c = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        ww.driver = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        switch(mm.local_19c) {
        case 0:
            trim_name(&designer_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x23fd;
            break;
        case 1:
            trim_name(&engineer_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x23fe;
            break;
        case 2:
            trim_name(&mechanic_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x23ff;
            break;
        case 3:
            trim_name(&commercial_manager_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x2400;
            break;
        }
        LoadStringA(app_instance, mm.string_id, &text_buffer, 0xff);
        ww.format_2 = &text_buffer;
        sprintf(text_9, ww.format_2, mm.trimmed);
        LoadStringA(app_instance, 0x2201, &title_buffer, 0xff);
        ww.title_3 = &title_buffer;
        show_message_box(main_window, text_9, ww.title_3, 0);
    }
    mm.local_194 = &stand_in_drivers + 1;
    for (c = 0; c < stand_in_drivers; c = c + 1) {
        mm.local_19c = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        ww.driver = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        LoadStringA(app_instance, mm.local_19c + 0x134, &title_buffer, 0xff);
        ww.title_2 = &title_buffer;
        LoadStringA(app_instance, 0x23a0, &text_buffer, 0xff);
        ww.format = &text_buffer;
        sprintf(text_9, ww.format, ww.title_2, driver_name(ww.driver));
        LoadStringA(app_instance, 0x2201, &title_buffer, 0xff);
        ww.title = &title_buffer;
        show_message_box(main_window, text_9, ww.title, 0);
    }
    stand_in_drivers = 0;
    ended_contracts = stand_in_drivers;
}
