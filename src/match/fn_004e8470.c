// MATCH: exact
// Oracle function at virtual address 0x004e8470.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c994;
extern char text_buffer;
extern int DAT_006dc704;
extern short player_team;
extern char title_buffer;
extern int DAT_006e8ed0;
extern int main_window;
extern int app_instance;
extern short current_year;
extern char s_general_edy_0071aff8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004dee50(void);
int FUN_004e85a0(void);
int FUN_004e9040(void);
int FUN_004e9750(void);
int FUN_004e9f30(void);
int FUN_004ea7b0(void);

void FUN_004e8470(unsigned int param_1)
{
    struct {
        int message;
        int title;
    } f;

    DAT_006dc704 = DAT_006e8ed0;
    load_file(s_general_edy_0071aff8, DAT_006dc704, 0x7bc0);
    DAT_0069c994 = (int)(short)player_team;
    switch(param_1) {
    case 0:
        FUN_004e9040();
        break;
    case 1:
        FUN_004e9750();
        break;
    case 2:
        FUN_004e9f30();
        break;
    case 3:
        if ((int)(short)current_year == 0x7cc) {
            LoadStringA(app_instance, 0x9c5, &title_buffer, 0xff);
            f.title = (int)&title_buffer;
            LoadStringA(app_instance, 0x1b92, &text_buffer, 0xff);
            f.message = (int)&text_buffer;
            FUN_0044d760(main_window, f.message, f.title, 0x30);
        }
        else {
            DAT_00645d02 = 0xffff;
            FUN_004dee50();
        }
        break;
    case 4:
        FUN_004e85a0();
        break;
    case 5:
        FUN_004ea7b0();
        break;
    }
}
