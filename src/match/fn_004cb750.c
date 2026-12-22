// MATCH: exact
// Oracle function at virtual address 0x004cb750.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern int DAT_005c94e0;
extern int DAT_005ca010;
extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern int app_instance;
unsigned char * driver_name(int param_1);
int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4);
char * trim_name(char *param_1, char *param_2);
int sprintf();

void FUN_004cb750(void)
{
    struct head_frame {
        char *local_23c;
        char *local_238;
        char *local_234;
        char *local_230;
        char *local_22c;
        int local_228;
    } ww;
    int jj;
    struct mid_frame {
        unsigned char local_220 [132];
        int local_19c;
        UINT local_198;
        int *local_194;
    } mm;
    char pp [400];
    mm.local_194 = &DAT_005ca010 + 1;
    for (jj = 0; jj < DAT_005ca010; jj = jj + 1) {
        mm.local_19c = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        ww.local_228 = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        switch(mm.local_19c) {
        case 0:
            trim_name(&designer_names + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x23fd;
            break;
        case 1:
            trim_name(&engineer_names + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x23fe;
            break;
        case 2:
            trim_name(&mechanic_names + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x23ff;
            break;
        case 3:
            trim_name(&commercial_manager_names + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x2400;
            break;
        }
        LoadStringA(app_instance, mm.local_198, &text_buffer, 0xff);
        ww.local_22c = &text_buffer;
        sprintf(pp, ww.local_22c, mm.local_220);
        LoadStringA(app_instance, 0x2201, &title_buffer, 0xff);
        ww.local_230 = &title_buffer;
        FUN_0044d8a0(main_window, pp, ww.local_230, 0);
    }
    mm.local_194 = &DAT_005c94e0 + 1;
    for (jj = 0; jj < DAT_005c94e0; jj = jj + 1) {
        mm.local_19c = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        ww.local_228 = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        LoadStringA(app_instance, mm.local_19c + 0x134, &title_buffer, 0xff);
        ww.local_234 = &title_buffer;
        LoadStringA(app_instance, 0x23a0, &text_buffer, 0xff);
        ww.local_238 = &text_buffer;
        sprintf(pp, ww.local_238, ww.local_234, driver_name(ww.local_228));
        LoadStringA(app_instance, 0x2201, &title_buffer, 0xff);
        ww.local_23c = &title_buffer;
        FUN_0044d8a0(main_window, pp, ww.local_23c, 0);
    }
    DAT_005c94e0 = 0;
    DAT_005ca010 = DAT_005c94e0;
}
