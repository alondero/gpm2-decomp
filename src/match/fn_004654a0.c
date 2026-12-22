// MATCH: exact
// Oracle function at virtual address 0x004654a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern short DAT_00645d02;
extern char DAT_0066d110;
extern char text_buffer;
extern short player_team;
extern int app_instance;
int FUN_00407c70(int param_1);
int FUN_00465570(unsigned int param_1);
int sprintf();

void FUN_004654a0(void)
{
    struct {
        char *title7;
        char *title5;
        char local_cc[200];
    } s;

    if (DAT_00645d02 == 5) {
        LoadStringA(app_instance, 0x2406, &text_buffer, 0xff);
        s.title5 = &text_buffer;
        FUN_00465570(s.title5);
    }
    else if (DAT_00645d02 == 7) {
        LoadStringA(app_instance, 0x2700, &text_buffer, 0xff);
        s.title7 = &text_buffer;
        sprintf(s.local_cc, s.title7, &DAT_0066d110);
        FUN_00465570(s.local_cc);
        FUN_00407c70((int)player_team);
    }
}
