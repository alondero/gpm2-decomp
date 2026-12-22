// MATCH: exact
// Oracle function at virtual address 0x00464030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern int DAT_006b7414;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int FUN_00406e20(unsigned char param_1);
int FUN_00407470(void);
int FUN_0040d630(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00462e80(void);
int FUN_004641b0(int param_1, int param_2);
unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_00464bd0(int param_1, int param_2, int param_3, unsigned char param_4);
int book_payment(unsigned int param_1, int param_2, int param_3);
int FUN_00477e50(void);
int FUN_004c9950(int param_1, int param_2);
int FUN_004e5950(unsigned int param_1, unsigned int param_2, unsigned int param_3);

void FUN_00464030(void)
{
    int pp;
    int mm;

    if (panel_control == 1) {
        FUN_00406e20(0);
        LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
        pp = (int)&title_buffer;
        LoadStringA(app_instance, 0x960, &text_buffer, 0xff);
        mm = (int)&text_buffer;
        FUN_0044d760(main_window, mm, pp, 0);
        if (book_payment((int)player_team, 0x16, DAT_006b7414) != 3) {
            FUN_00464a80(DAT_0069c994, (int)player_team, DAT_0069c99c);
            FUN_00464bd0(DAT_0069c994, (int)player_team, DAT_0069c99c, 1);
            FUN_0040d630(1);
            FUN_004e5950(0x26, DAT_0069c994, 0);
            if (FUN_004c9950(DAT_0069c994, DAT_0069c99c) >= FUN_004c9950((int)player_team, DAT_0069c99c)) {
                FUN_004641b0((int)player_team, DAT_0069c99c);
            }
            FUN_00477e50();
        }
        else {
            FUN_00407470();
        }
    }
    else if (panel_control == 0) {
        FUN_00406e20(4);
        FUN_00462e80();
    }
}
