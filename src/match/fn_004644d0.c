// MATCH: exact
// Oracle function at virtual address 0x004644d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char team_names;
extern char DAT_006b2250;
extern int DAT_006b7414;
extern int DAT_006be6f4;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char DAT_006dd500;
extern int app_instance;
extern char DAT_00715f80;
extern char DAT_00717ae0;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern int _DAT_006e5738;
extern int _DAT_006e5750;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00404210(unsigned char param_1);
int FUN_00407470(void);
int FUN_00450270(int param_1, int param_2);
int FUN_00459110(void);
int FUN_00464030(void);
int FUN_00464750(void);
int FUN_00464920(void);
int FUN_00464cd0(int param_1, int param_2, int param_3);
int FUN_00476d50(int param_1, int param_2);
unsigned char * FUN_004a63f0(unsigned int param_1, unsigned int param_2);
int sprintf();
int strcpy();

void FUN_004644d0(void)
{
    struct {
        int ss;
        int ff;
        int vv;
        int local_d4;
        char local_d0[200];
        int local_8;
    } s;

    LoadStringA(app_instance, 0x12f5, &text_buffer, 0xff);
    s.vv = (int)&text_buffer;
    strcpy(&DAT_006dd500, s.vv);
    _DAT_006e5738 = 0x6e;
    _DAT_006e5750 = FUN_00404210(DAT_006dd500);
    FUN_00450270(0, 0);
    FUN_00450270(1, 0);
    DAT_006be6f4 = FUN_00464030;
    s.local_8 = FUN_00464cd0(DAT_0069c994, (int)player_team, DAT_0069c99c);
    if (s.local_8 == -1) {
        if (DAT_00695f00 == FUN_00459110) {
            s.local_d4 = FUN_00476d50(DAT_0069c994, DAT_0069c99c - 0x13);
        }
        else {
            s.local_d4 = *(int *)(&DAT_006b2250 +
                (((unsigned int)(unsigned char)(&DAT_00715f80)[DAT_0069c99c] + DAT_0069c99c * 0x10) - 1) * 6);
        }
        LoadStringA(app_instance, 0x1f3b, &text_buffer, 0xff);
        s.ff = (int)&text_buffer;
        sprintf(s.local_d0, s.ff,
            &team_names + (unsigned int)teams[DAT_0069c994].name * 0x14,
            FUN_004a63f0(&DAT_00717ae0, s.local_d4));
        text_colour = 0xb;
        draw_text(s.local_d0, 0xaf, 0x140, 0);
        DAT_006be6f4 = FUN_00464750;
        DAT_006b7414 = s.local_d4;
    }
    else {
        LoadStringA(app_instance, 0x1f3d, &text_buffer, 0xff);
        s.ss = (int)&text_buffer;
        sprintf(s.local_d0, s.ss,
            &team_names + (unsigned int)teams[DAT_0069c994].name * 0x14,
            (&PTR_s_Electrical_System_0071d330)[s.local_8]);
        text_colour = 0xb;
        draw_text(s.local_d0, 0xaf, 0x140, 0);
        DAT_006be6f4 = FUN_00464920;
        DAT_006b7414 = s.local_8;
    }
    FUN_00407470();
}
